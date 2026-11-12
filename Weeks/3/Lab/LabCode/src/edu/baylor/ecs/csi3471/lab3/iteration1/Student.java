package edu.baylor.ecs.csi3471.lab3.iteration1;

public class Student {

    private String  name;
    private int     id;
    private float   gpa;

    void setName(String str) {
        this.name = str;
    }

    void setId(int n) {
        this.id = n;
    }

    void setGpa(float b) {
        this.gpa = b;
    }

    String getName() {
        return this.name;
    }

    int getId() {
        return this.id;
    }

    float getGpa() {
        return this.gpa;
    }

}
