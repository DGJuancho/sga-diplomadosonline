package entities;

import java.util.List;

public abstract class AcademicProgram {
    private final ProgramType programType;

    protected AcademicProgram(ProgramType programType) {
        if (programType == null) {
            throw new IllegalArgumentException("El tipo de programa académico no debe estar vacío");
        }
        this.programType = programType;
    }

    public ProgramType getProgramType() {
        return programType;
    }

    public String getProgramName() {
        return programType.getDisplayName();
    }

    protected boolean hasAllThreeGrades(List<Double> grades) {
        if (grades == null || grades.size() < 3) {
            return false;
        }
        for (int i = 0; i < 3; i++) {
            if (grades.get(i) == null) {
                return false;
            }
        }
        return true;
    }

    public abstract boolean isApproved(List<Double> grades);

}
