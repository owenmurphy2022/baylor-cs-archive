class Seminar {
  public static EStatus enrollStudent(Student stu) {
    Status status = Course.isStudentEligible(stu);

    EStatus eStatus = new EStatus();

    if (status.getEligible) {
      eStatus.setEnrolled(true);
    } else {
      eStatus.setEnrolled(false);
    }

    return eStatus;
  }
}
