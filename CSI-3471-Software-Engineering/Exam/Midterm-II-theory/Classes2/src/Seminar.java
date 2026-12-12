public class Seminar {

    public EStatus enrollStudent(Student stu) {
        boolean isEligible = false;
        Status status = Course.isStudentEligible(stu);

        if (status.isEligible) { isEligible = true; }

        EStatus eStatus = new EStatus(isEligible);

        return eStatus;
    }
}
