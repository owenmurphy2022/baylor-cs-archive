package edu.baylor.ecs.csi3471.lab3.iteration3;

import java.util.Objects;

public class Person {

    /* static: 1 variable shared among all instance of classes
    *  private: only accessible within class */
    private static int population = 0;
    String  name;
    int     id;

    Person() { Person.population++; }

    @Override
    public boolean equals(Object o) {
        if (this == o) return true;
        if (o == null || getClass() != o.getClass()) return false;
        Person person = (Person) o;
        return id == person.id &&
                Objects.equals(name, person.name);
    }

    @Override
    public int hashCode() {
        return Objects.hash(name, id);
    }

    public static int getPopulation() { return Person.population; }

    void setName(String str) { this.name = str; }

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
