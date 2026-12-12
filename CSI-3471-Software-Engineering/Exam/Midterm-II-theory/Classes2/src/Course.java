import java.util.List;

public class Course {

    public static List<Seminar> prerequisite;

    public static Status isStudentEligible(Student stu) {
        boolean isElligible = false;

        List<Seminar> seminar = stu.getSeminarHistory();

        // check if student has all prereq(s) to take this course
        if (seminar.containsAll(prerequisite)) { isElligible = true; }

        Status eligibilityStatus = new Status(isElligible);

        return eligibilityStatus;
    }
}
