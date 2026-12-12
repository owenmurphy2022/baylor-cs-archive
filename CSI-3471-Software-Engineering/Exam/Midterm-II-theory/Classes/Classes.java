public class Course {

    public static List<Seminar> prerequisite;

    public static Status isStudentEligible(Student stu) {
        boolean isElligible = false;

        List<Seminar> seminar = stu.getSeminarHistory();

        if (seminar.containsAll(prerequisite)) { isElligible = true; } // check if student has all prereq(s) to take this course

        Status eligibilityStatus = new Status(isElligible);

        return eligibilityStatus;
    }
}
public class EStatus {

    private boolean enrolled;

    public EStatus(boolean isEligible) { this.enrolled = isEligible; }
}
public class Seminar {

    public EStatus enrollStudent(Student stu) {
        boolean isEligible = false;
        Status status = Course.isStudentEligible(stu);

        if (status.isEligible) { isEligible = true; }

        EStatus eStatus = new EStatus(isEligible);

        return eStatus;
    }
}
public class Status {

    public boolean isEligible;

    public Status(boolean isEligible) { this.isEligible = isEligible; }
}
public class Student {

    private List<Seminar> seminarHistory;

    public void enroll(Seminar sem) { EStatus eStatus = sem.enrollStudent(this); }

    public List<Seminar> getSeminarHistory() { return seminarHistory; }
}
