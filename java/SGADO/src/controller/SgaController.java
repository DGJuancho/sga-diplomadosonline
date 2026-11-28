package controller;

import entities.Person;
import entities.Professor;
import entities.Student;
import java.util.ArrayDeque;
import java.util.ArrayList;
import java.util.Deque;
import java.util.LinkedHashMap;
import java.util.List;
import java.util.Locale;
import java.util.Map;
import java.util.Queue;
import persistence.FileManager;

public class SgaController {

    public record GradeRecord(Student student, double grade) {
    }

    private final FileManager fileManager;
    private final Map<String, Student> students;
    private final Map<String, Professor> professors;
    private final Deque<GradeRecord> gradeHistory;
    private final Queue<Student> pendingCertificates;

    public SgaController(FileManager fileManager) {
        if (fileManager == null) {
            throw new IllegalArgumentException("FileManager no puede ser nulo.");
        }
        this.fileManager = fileManager;
        this.students = new LinkedHashMap<>();
        this.professors = new LinkedHashMap<>();
        this.gradeHistory = new ArrayDeque<>();
        this.pendingCertificates = new ArrayDeque<>();
        loadInitialData();
    }

    private String normalizeId(String nationalId) {
        return nationalId == null ? "" : nationalId.trim().toUpperCase(Locale.ROOT);
    }

    public final void loadInitialData() {
        students.clear();
        professors.clear();

        for (Student student : fileManager.readStudents()) {
            students.put(normalizeId(student.getNationalId()), student);
        }

        for (Professor professor : fileManager.readProfessors()) {
            professors.put(normalizeId(professor.getNationalId()), professor);
        }
    }

    public Person findPersonById(String nationalId) {
        String cleanId = normalizeId(nationalId);
        if (students.containsKey(cleanId)) {
            return students.get(cleanId);
        }
        if (professors.containsKey(cleanId)) {
            return professors.get(cleanId);
        }
        return null;
    }

    public boolean registerStudent(Student student) {
        if (student == null) {
            return false;
        }
        students.put(normalizeId(student.getNationalId()), student);
        fileManager.saveAllStudents(new ArrayList<>(students.values()));
        return true;
    }

    public boolean registerProfessor(Professor professor) {
        if (professor == null) {
            return false;
        }
        professors.put(normalizeId(professor.getNationalId()), professor);
        fileManager.saveAllProfessors(new ArrayList<>(professors.values()));
        return true;
    }

    public boolean addGradeToStudent(String nationalId, double grade) {
        Student student = students.get(normalizeId(nationalId));
        if (student == null) {
            return false;
        }
        if (!student.addGrade(grade)) {
            return false;
        }
        gradeHistory.push(new GradeRecord(student, grade));
        fileManager.saveAllStudents(new ArrayList<>(students.values()));
        return true;
    }

    public GradeRecord undoLastGrade() {
        if (gradeHistory.isEmpty()) {
            return null;
        }
        GradeRecord removed = gradeHistory.pop();
        removed.student().removeLastGrade();
        fileManager.saveAllStudents(new ArrayList<>(students.values()));
        return removed;
    }

    public List<Student> generateCertificateQueue() {
        pendingCertificates.clear();

        for (Student student : students.values()) {
            if (student.isApproved()) {
                pendingCertificates.offer(student);
            }
        }

        List<Student> graduates = new ArrayList<>();
        while (!pendingCertificates.isEmpty()) {
            Student approvedStudent = pendingCertificates.poll();
            if (approvedStudent != null) {
                graduates.add(approvedStudent);
            }
        }

        fileManager.savePendingCertificates(graduates);
        return graduates;
    }

    public List<Student> getAllStudents() {
        return new ArrayList<>(students.values());
    }

    public List<Professor> getAllProfessors() {
        return new ArrayList<>(professors.values());
    }
}