package entities;

import java.util.List;

public class Bootcamp extends AcademicProgram {

    private static final double MIN_GRADE_APPROVAL = 14.0;

    public Bootcamp() {
        super(ProgramType.BOOTCAMP);
    }

    @Override
    public boolean isApproved(List<Double> grades) {
        if (!hasAllThreeGrades(grades)) {
            return false;
        }
        for (int i = 0; i < 3; i++) {
            if (grades.get(i) < MIN_GRADE_APPROVAL) {
                return false;
            }
        }
        return true;
    }
}
