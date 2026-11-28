package entities;

public abstract class Person {

    private final String nationalId;
    private final String fullName;
    private final String email;

    public Person(String nationalId, String fullName, String email) {
        this.nationalId = nationalId.trim().toUpperCase();
        this.fullName = fullName.trim();
        this.email = email.trim().toLowerCase();
    }

    public String getNationalId() {
        return nationalId;
    }

    public String getFullName() {
        return fullName;
    }

    public String getEmail() {
        return email;
    }

    public abstract String getRole();

}
