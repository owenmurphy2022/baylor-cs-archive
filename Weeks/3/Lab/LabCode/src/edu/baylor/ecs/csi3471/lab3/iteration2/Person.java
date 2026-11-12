package edu.baylor.ecs.csi3471.lab3.iteration2;

public class Person {

    /* static: 1 variable shared among all instance of classes
    *  private: only accessible within class */
    private static int  population = 0;
    private String      name;
    private int         id;

    Person() { Person.population++; }

    public static int getPopulation() { return Person.population; }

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
