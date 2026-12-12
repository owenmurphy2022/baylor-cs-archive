package edu.baylor.ecs.csi3471.lab3.iteration2;

public class Student extends Person {

    private float       gpa;
    private static int  population = 0;

    Student() { Student.population++; }

    void setGpa(float b) {
        this.gpa = b;
    }

    float getGpa() {
        return this.gpa;
    }

    public static int getPopulation() { return Student.population; }

}
