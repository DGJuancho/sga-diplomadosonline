package entities;

import java.util.List;

public class Course extends AcademicProgram {
    
    private static final double MIN_APPROVAL_AVERAGE = 10.0;

    public Course() {
        super(ProgramType.COURSE);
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
