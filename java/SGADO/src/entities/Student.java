package entities;

import java.util.ArrayList;
import java.util.List;

public class Student extends Person {

    private static final int MAX_GRADES = 3;
    private static final double MIN_GRADE = 0.0;
    private static final double MAX_GRADE = 20.0;

    private final AcademicProgram program;
    private final List<Double> gradesList;

    public Student(
            String nationalId,
            String fullName,
            String email,
            AcademicProgram program) {
        this(nationalId, fullName, email, program, null);
    }

    public Student(
            String nationalId,
            String fullName,
            String email,
            AcademicProgram program,
            List<Double> gradesList) {
        super(nationalId, fullName, email);

        if (program == null) {
            throw new IllegalArgumentException("El programa académico no puede estar vacío.");
        }
        this.program = program;

        this.gradesList = new ArrayList<>(MAX_GRADES);
        for (int i = 0; i < MAX_GRADES; i++) {
            Double initialGrade = (gradesList != null && i < gradesList.size())
                    ? gradesList.get(i)
                    : null;
            this.gradesList.add(initialGrade);
        }
    }

    @Override
    public String getRole() {
        return "Estudiante";
    }

    public String getProgramName() {
        return program.getProgramName();
    }

    public List<Double> getGradesList() {
        return gradesList;
    }

    public boolean addGrade(double grade) {
        if (grade < MIN_GRADE || grade > MAX_GRADE) {
            return false;
        }
        for (int i = 0; i < gradesList.size(); i++) {
            if (gradesList.get(i) == null) {
                gradesList.set(i, grade);
                return true;
            }
        }
        return false;
    }

    public boolean removeLastGrade() {
        for (int i = gradesList.size() - 1; i >= 0; i--) {
            if (gradesList.get(i) != null) {
                gradesList.set(i, null);
                return true;
            }
        }
        return false;
    }

    public boolean hasAvailableGradeSlot() {
        for (Double grade : gradesList) {
            if (grade == null) {
                return true;
            }
        }
        return false;
    }

    public double calculateAverage() {
        double sum = 0.0;
        int count = 0;
        for (Double grade : gradesList) {
            if (grade != null) {
                sum += grade;
                count++;
            }
        }
        return count == 0 ? 0.0 : sum / count;
    }

    public boolean isApproved() {
        return program.isApproved(gradesList);
    }

}