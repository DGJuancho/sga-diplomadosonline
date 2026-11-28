package entities;

import java.util.List;

public class Diploma extends AcademicProgram {

    private static final double MIN_APPROVAL_AVERAGE = 14.0;

    public Diploma() {
        super(ProgramType.DIPLOMA);
    }

    @Override
    public boolean isApproved(List<Double> grades) {
        if (!hasAllThreeGrades(grades)) {
            return false;
        }
        double average = (grades.get(0) + grades.get(1) + grades.get(2)) / 3.0;
        return average >= MIN_APPROVAL_AVERAGE;
    }
}
