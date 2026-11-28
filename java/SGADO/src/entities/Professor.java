package entities;

public class Professor extends Person {
    private final String specialty;
    private final String assignedSubject;

    public Professor(String nationalId, String fullName, String email, String specialty, String assignedSubject) {
        super(nationalId, fullName, email);
        this.specialty = specialty.strip();
        this.assignedSubject = assignedSubject.strip();
    }

    @Override
    public String getRole() {
        return "Profesor";
    }

    public String getSpecialty() {
        return specialty;
    }

    public String getAssignedSubject() {
        return assignedSubject;
    }

}
