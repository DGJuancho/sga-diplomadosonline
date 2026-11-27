package entities;

import java.util.List;

public abstract class AcademicProgram {
    private String programName;

    protected AcademicProgram(String programName) {
        this.programName = programName;
    }

    public String getProgramName() {
        return programName;
    }

    public abstract boolean isApproved(List<Double> grades);

}
