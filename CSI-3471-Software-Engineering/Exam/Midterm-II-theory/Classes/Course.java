class Course {

  List<Seminar> prereq;

  public static Status isStudentEligible(Student stu) {
    List<Seminar> seminar = stu.getSeminarHistory();



    Status eligibilityStatus = new Status(seminar);

    return eligibilityStatus;
  }
}
