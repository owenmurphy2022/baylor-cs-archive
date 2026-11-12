package edu.baylor.ecs.csi3471.lab3.iteration4;

import java.util.Objects;

public class Student extends Person {

    float   gpa;
    private static int population = 0;

    Student() {
        super();
        Student.population++;
    }

    @Override
    public boolean equals(Object o) {
        if (this == o) return true;
        if (o == null || getClass() != o.getClass()) return false;
        if (!super.equals(o)) return false;
        Student student = (Student) o;
        return Float.compare(student.gpa, gpa) == 0;
    }

    @Override
    public int hashCode() {
        return Objects.hash(super.hashCode(), gpa);
    }

    void setGpa(float b) {
        this.gpa = b;
    }

    float getGpa() {
        return this.gpa;
    }

    public static int getPopulation() { return Student.population; }

}

