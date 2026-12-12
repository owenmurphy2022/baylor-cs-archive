package edu.baylor.ecs.csi3471.lab3.iteration1;

public class Person {

    private String  name;
    private int     id;

    void setName(String str) {
        this.name = str;
    }

    void setId(int n) {
        this.id = n;
    }

    String getName() {
        return this.name;
    }

    int getId() {
        return this.id;
    }
}
