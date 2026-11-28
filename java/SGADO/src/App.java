import controller.SgaController;
import controller.SgaController.GradeRecord;
import entities.Bootcamp;
import entities.Course;
import entities.Diploma;
import entities.Person;
import entities.Professor;
import entities.Student;
import java.util.List;
import java.util.Locale;
import java.util.Scanner;
import java.util.stream.Collectors;
import persistence.FileManager;

public class App {

    public static void main(String[] args) {
        FileManager fileManager = new FileManager("data");
        SgaController sga = new SgaController(fileManager);

        try (Scanner scanner = new Scanner(System.in)) {
            while (true) {
                System.out.println("\n=== SGA-DO: SISTEMA DIPLOMADOSONLINE ===");
                System.out.println("1. Registrar Alumno");
                System.out.println("2. Registrar Profesor");
                System.out.println("3. Registrar Notas a un Alumno");
                System.out.println("4. Deshacer Último Registro de Nota");
                System.out.println("5. Generar Cola de Certificados");
                System.out.println("6. Mostrar Reporte General");
                System.out.println("7. Salir");
                System.out.println("========================================");
                System.out.print("Seleccione una opción (1-7): ");

                String option = scanner.nextLine().trim();

                switch (option) {
                    case "1" -> registerStudentFlow(scanner, sga);
                    case "2" -> registerProfessorFlow(scanner, sga);
                    case "3" -> addGradeFlow(scanner, sga);
                    case "4" -> undoGradeFlow(sga);
                    case "5" -> generateCertificatesFlow(sga);
                    case "6" -> showGeneralReportFlow(sga);
                    case "7" -> {
                        System.out.println("¡Gracias por usar el sistema SGA-DO!");
                        return;
                    }
                    default -> System.out.println("Error: Ingrese un valor numérico válido (1-7).");
                }
            }
        }
    }

    private static void registerStudentFlow(Scanner scanner, SgaController sga) {
        System.out.print("Ingrese la cédula (Ej: V-101): ");
        String nationalId = scanner.nextLine().trim().toUpperCase(Locale.ROOT);

        if (nationalId.isEmpty()) {
            System.out.println("\n❌ Error: La cédula no puede estar vacía.");
            return;
        }

        if (sga.findPersonById(nationalId) != null) {
            System.out.println("\n❌ Error: La cédula '" + nationalId + "' ya se encuentra registrada en el sistema.");
            return;
        }

        System.out.print("Ingrese el nombre completo: ");
        String fullName = scanner.nextLine().trim();

        System.out.print("Ingrese el correo electrónico: ");
        String email = scanner.nextLine().trim();

        var program = selectProgram(scanner);
        Student newStudent = new Student(nationalId, fullName, email, program);
        sga.registerStudent(newStudent);
        System.out.println("\n¡Estudiante registrado exitosamente! ✅");
    }

    private static entities.AcademicProgram selectProgram(Scanner scanner) {
        while (true) {
            System.out.println("\nSeleccione el tipo de programa:");
            System.out.println("1. Curso");
            System.out.println("2. Diplomado");
            System.out.println("3. Bootcamp");
            System.out.print("Opción (1-3): ");

            String progOption = scanner.nextLine().trim();
            switch (progOption) {
                case "1" -> {
                    return new Course();
                }
                case "2" -> {
                    return new Diploma();
                }
                case "3" -> {
                    return new Bootcamp();
                }
                default -> System.out.println("❌ Opción inválida. Debe seleccionar 1, 2 o 3.");
            }
        }
    }

    private static void registerProfessorFlow(Scanner scanner, SgaController sga) {
        System.out.print("Ingrese la cédula (Ej. V-101): ");
        String nationalId = scanner.nextLine().trim().toUpperCase(Locale.ROOT);

        if (nationalId.isEmpty()) {
            System.out.println("\n❌ Error: La cédula no puede estar vacía.");
            return;
        }

        if (sga.findPersonById(nationalId) != null) {
            System.out.println("\n❌ Error: La cédula '" + nationalId + "' ya se encuentra registrada en el sistema.");
            return;
        }

        System.out.print("Ingrese el nombre completo: ");
        String fullName = scanner.nextLine().trim();

        System.out.print("Ingrese el correo electrónico: ");
        String email = scanner.nextLine().trim();

        System.out.print("Ingrese el nombre de su especialidad: ");
        String specialty = scanner.nextLine().trim();

        System.out.print("Ingrese el nombre de la materia: ");
        String assignedSubject = scanner.nextLine().trim();

        Professor newProfessor = new Professor(nationalId, fullName, email, specialty, assignedSubject);
        sga.registerProfessor(newProfessor);
        System.out.println("\n¡Profesor agregado exitosamente! ✅");
    }

    private static void addGradeFlow(Scanner scanner, SgaController sga) {
        System.out.print("Ingrese la cédula (Ej: V-101): ");
        String nationalId = scanner.nextLine().trim().toUpperCase(Locale.ROOT);

        Person person = sga.findPersonById(nationalId);
        if (person == null) {
            System.out.println("\n❌ Error: La cédula: '" + nationalId + "' no se encuentra registrada en el sistema.");
            return;
        }

        if (person instanceof Professor prof) {
            System.out.println(
                    "\n❌ Error: La cédula: '" + nationalId + "' pertenece al profesor: '" + prof.getFullName() + "'.");
            return;
        }

        
        if (person instanceof Student student) {
            if (!student.hasAvailableGradeSlot()) {
                System.out.println("\n⚠️ Aviso: El alumno '" + student.getFullName()
                        + "' ya alcanzó el límite máximo de 3 notas.");
                return;
            }
            System.out.println("\n✔️ Se agregará la nota al alumno: '" + student.getFullName() + "'");
            System.out.print("Ingrese la nota del estudiante (0.0 - 20.0): ");
            String gradeInput = scanner.nextLine().trim();

            try {
                double grade = Double.parseDouble(gradeInput);
                if (grade < 0.0 || grade > 20.0) {
                    System.out.println("\n❌ Error: La nota debe estar comprendida entre 0.0 y 20.0.");
                    return;
                }

                if (sga.addGradeToStudent(nationalId, grade)) {
                    System.out.println(
                            "\n✅ Nota " + grade + " registrada exitosamente para " + student.getFullName() + ".");
                } else {
                    System.out.println(
                            "\n❌ Error: No se pudo agregar la nota. Verifique si el alumno ya alcanzó el límite máximo de notas.");
                }
            } catch (NumberFormatException e) {
                System.out.println("\n❌ Error: Ingrese un valor numérico válido");
            }
        }
    }

    private static void undoGradeFlow(SgaController sga) {
        System.out.println("\n--- DESHACER ÚLTIMO REGISTRO DE NOTA (PILAS LIFO) ---");
        GradeRecord removed = sga.undoLastGrade();
        if (removed == null) {
            System.out.println("\n❌ Error: El historial de notas está vacío. No hay acciones para deshacer.");
        } else {
            System.out.println("\n✅ Éxito: Se ha deshecho la última nota (" + removed.grade()
                    + ") registrada para el alumno: " + removed.student().getFullName() + ".");
        }
    }

    private static void generateCertificatesFlow(SgaController sga) {
        System.out.println("\n--- GENERAR COLA DE CERTIFICADOS (FIFO) ---");
        List<Student> graduates = sga.generateCertificateQueue();
        if (!graduates.isEmpty()) {
            System.out.println("\n✅ Éxito: Se ha generado el archivo 'certificados_pendientes.txt'");
        } else {
            System.out.println(
                    "\n⚠️ Aviso: No se encontraron estudiantes aprobados para generar certificados en este momento.");
        }
    }

    private static void showGeneralReportFlow(SgaController sga) {
        System.out.println("\n==================================================");
        System.out.println("        SGA-DO: REPORTE GENERAL DE LA ACADEMIA     ");
        System.out.println("==================================================");

        List<Student> students = sga.getAllStudents();
        List<Professor> professors = sga.getAllProfessors();

        System.out.println("\n--- ALUMNOS REGISTRADOS ---");
        if (students.isEmpty()) {
            System.out.println("No hay alumnos registrados.");
        } else {
            for (Student student : students) {
                String status = student.isApproved() ? "APROBADO" : "REPROBADO";

                String gradesStr = student.getGradesList().stream()
                        .filter(g -> g != null)
                        .map(g -> String.format(Locale.ROOT, "%.1f", g))
                        .collect(Collectors.joining(", "));
                if (gradesStr.isEmpty()) {
                    gradesStr = "Sin notas";
                }

                double avg = student.calculateAverage();
                System.out.println("• [" + student.getNationalId() + "] " + student.getFullName());
                System.out.printf(Locale.ROOT,
                        "  Programa: %s | Notas: [%s] | Promedio: %.1f | Estatus: %s%n",
                        student.getProgramName(), gradesStr, avg, status);
            }
        }

        System.out.println("\n--- PROFESORES ACTIVOS ---");
        if (professors.isEmpty()) {
            System.out.println("No hay profesores registrados.");
        } else {
            for (Professor prof : professors) {
                System.out.println("• [" + prof.getNationalId() + "] " + prof.getFullName()
                        + " | Especialidad: " + prof.getSpecialty()
                        + " | Materia: " + prof.getAssignedSubject());
            }
        }
    }
}