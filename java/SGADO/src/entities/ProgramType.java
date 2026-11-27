package entities;

public enum ProgramType {
    COURSE("Curso"),
    DIPLOMA("Diplomado"),
    BOOTCAMP("Bootcamp");

    private final String displayName;

    ProgramType(String displayName) {
        this.displayName = displayName;
    }

    public String getDisplayName() {
        return displayName;
    }
}