import java.util.List;

public class Student {

    private List<Seminar> seminarHistory;

    public void enroll(Seminar sem) { EStatus eStatus = sem.enrollStudent(this); }

    public List<Seminar> getSeminarHistory() { return seminarHistory; }
}
