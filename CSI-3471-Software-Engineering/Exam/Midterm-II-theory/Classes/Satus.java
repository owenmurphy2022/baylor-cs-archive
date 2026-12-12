class Status {

  private boolean eligible;

  public Status(List<Seminar> sem) {
    if (/* seminar qualitifies */) {
      eligible = true;
    } else {
      eligible = false;
    }
  }

  public boolean getEligible() {
    return this.eligible;
  }

}
