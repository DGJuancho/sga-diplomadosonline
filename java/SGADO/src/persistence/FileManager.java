package persistence;

import entities.AcademicProgram;
import entities.Bootcamp;
import entities.Course;
import entities.Diploma;
import entities.Professor;
import entities.Student;
import java.io.BufferedReader;
import java.io.BufferedWriter;
import java.io.IOException;
import java.nio.charset.StandardCharsets;
import java.nio.file.Files;
import java.nio.file.Path;
import java.nio.file.Paths;
import java.util.ArrayList;
import java.util.List;
import java.util.Locale;

public class FileManager {

    private final Path studentsFile;
    private final Path professorsFile;
    private final Path certificatesFile;

    public FileManager(String dataFolder) {
        Path basePath = Paths.get(dataFolder);
        this.studentsFile = basePath.resolve("alumnos.txt");
        this.professorsFile = basePath.resolve("profesores.txt");
        this.certificatesFile = basePath.resolve("certificados_pendientes.txt");
        ensureFilesExist();
    }

    private void ensureFilesExist() {
        try {
            if (studentsFile.getParent() != null) {
                Files.createDirectories(studentsFile.getParent());
            }
            if (!Files.exists(studentsFile)) {
                Files.createFile(studentsFile);
            }
            if (!Files.exists(professorsFile)) {
                Files.createFile(professorsFile);
            }
        } catch (IOException e) {
            throw new IllegalStateException("No se pudieron inicializar los archivos de datos: " + e.getMessage(), e);
        }
    }

    private AcademicProgram createProgramInstance(String programName) {
        String cleanName = programName.trim().toLowerCase(Locale.ROOT);
        return switch (cleanName) {
            case "curso", "course" -> new Course();
            case "diplomado", "diploma" -> new Diploma();
            case "bootcamp" -> new Bootcamp();
            default -> throw new IllegalArgumentException("Tipo de programa académico no reconocido: " + programName);
        };
    }

    private Double parseGradeToken(String token) {
        String clean = token.trim();
        if (clean.isEmpty() || clean.equals("0") || clean.equalsIgnoreCase("null")) {
            return null;
        }
        return Double.parseDouble(clean);
    }

    private Student parseStudentLine(String line) {
        String[] parts = line.trim().split(",");
        if (parts.length < 4) {
            throw new IllegalArgumentException("Línea de alumno incompleta: '" + line + "'");
        }

        String nationalId = parts[0].trim();
        String fullName = parts[1].trim();
        String email = parts[2].trim();
        String programStr = parts[3].trim();

        AcademicProgram programInstance = createProgramInstance(programStr);

        List<Double> grades = new ArrayList<>(3);
        for (int i = 4; i < 7; i++) {
            if (i < parts.length) {
                grades.add(parseGradeToken(parts[i]));
            } else {
                grades.add(null);
            }
        }

        return new Student(nationalId, fullName, email, programInstance, grades);
    }

    private String formatGrade(Double grade) {
        if (grade == null) {
            return "0";
        }
        if (Double.compare(grade, 0.0) == 0) {
            return "0.0";
        }
        if (grade == Math.rint(grade)) {
            return String.valueOf(grade.intValue());
        }
        return String.valueOf(grade);
    }

    private String formatStudentLine(Student student) {
        String programName = student.getProgramName();
        List<Double> grades = student.getGradesList();

        Double g0 = (grades.size() > 0) ? grades.get(0) : null;
        Double g1 = (grades.size() > 1) ? grades.get(1) : null;
        Double g2 = (grades.size() > 2) ? grades.get(2) : null;

        return String.format(
                Locale.ROOT,
                "%s, %s, %s, %s, %s, %s, %s",
                student.getNationalId(),
                student.getFullName(),
                student.getEmail(),
                programName,
                formatGrade(g0),
                formatGrade(g1),
                formatGrade(g2));
    }

    public List<Student> readStudents() {
        List<Student> students = new ArrayList<>();
        if (!Files.exists(studentsFile)) {
            return students;
        }
        try (BufferedReader reader = Files.newBufferedReader(studentsFile, StandardCharsets.UTF_8)) {
            String line;
            while ((line = reader.readLine()) != null) {
                if (!line.isBlank()) {
                    try {
                        students.add(parseStudentLine(line));
                    } catch (IllegalArgumentException ignored) {
                        // Omite líneas corruptas para no detener la carga.
                    }
                }
            }
        } catch (IOException e) {
            throw new IllegalStateException("Error al leer alumnos: " + e.getMessage(), e);
        }
        return students;
    }

    public void saveAllStudents(List<Student> students) {
        try (BufferedWriter writer = Files.newBufferedWriter(studentsFile, StandardCharsets.UTF_8)) {
            for (Student student : students) {
                writer.write(formatStudentLine(student));
                writer.newLine();
            }
        } catch (IOException e) {
            throw new IllegalStateException("Error al guardar alumnos: " + e.getMessage(), e);
        }
    }

    private Professor parseProfessorLine(String line) {
        String[] parts = line.trim().split(",");
        if (parts.length < 5) {
            throw new IllegalArgumentException("Línea de profesor incompleta: '" + line + "'");
        }
        return new Professor(
                parts[0].trim(),
                parts[1].trim(),
                parts[2].trim(),
                parts[3].trim(),
                parts[4].trim());
    }

    private String formatProfessorLine(Professor professor) {
        return String.format(
                Locale.ROOT,
                "%s, %s, %s, %s, %s",
                professor.getNationalId(),
                professor.getFullName(),
                professor.getEmail(),
                professor.getSpecialty(),
                professor.getAssignedSubject());
    }

    public List<Professor> readProfessors() {
        List<Professor> professors = new ArrayList<>();
        if (!Files.exists(professorsFile)) {
            return professors;
        }
        try (BufferedReader reader = Files.newBufferedReader(professorsFile, StandardCharsets.UTF_8)) {
            String line;
            while ((line = reader.readLine()) != null) {
                if (!line.isBlank()) {
                    try {
                        professors.add(parseProfessorLine(line));
                    } catch (IllegalArgumentException ignored) {
                        // Omite líneas corruptas para no detener la carga.
                    }
                }
            }
        } catch (IOException e) {
            throw new IllegalStateException("Error al leer profesores: " + e.getMessage(), e);
        }
        return professors;
    }

    public void saveAllProfessors(List<Professor> professors) {
        try (BufferedWriter writer = Files.newBufferedWriter(professorsFile, StandardCharsets.UTF_8)) {
            for (Professor professor : professors) {
                writer.write(formatProfessorLine(professor));
                writer.newLine();
            }
        } catch (IOException e) {
            throw new IllegalStateException("Error al guardar profesores: " + e.getMessage(), e);
        }
    }

    private String formatCertificateReport(List<Student> graduates) {
        StringBuilder sb = new StringBuilder();
        sb.append("=== REPORTE DE CERTIFICADOS PENDIENTES ===\n");
        sb.append("Total de graduandos en cola: ").append(graduates.size()).append("\n\n");

        for (int i = 0; i < graduates.size(); i++) {
            Student s = graduates.get(i);
            double avg = Math.round(s.calculateAverage() * 10.0) / 10.0;
            sb.append(i + 1).append(". [").append(s.getNationalId()).append("] ").append(s.getFullName()).append("\n");
            sb.append("   - Programa: ").append(s.getProgramName()).append("\n");
            sb.append("   - Promedio final: ").append(avg).append("\n");
            sb.append("   / Estatus: APROBADO\n\n");
        }

        sb.append("=========================================\n");
        sb.append("* Fin del reporte - Generado por SGA-DO *\n");
        return sb.toString();
    }

    public void savePendingCertificates(List<Student> graduates) {
        try (BufferedWriter writer = Files.newBufferedWriter(certificatesFile, StandardCharsets.UTF_8)) {
            writer.write(formatCertificateReport(graduates));
        } catch (IOException e) {
            throw new IllegalStateException("Error al guardar certificados pendientes: " + e.getMessage(), e);
        }
    }
}