package edu.baylor.ecs.csi3471;

public class Animal {

    int     id;
    String  name;
    String  animal;
    int     age;


    public Animal() { /* do nothing */ }

    Animal(String animal, int id, String name, int age) {
        this.name = name;
        this.id = id;
        this.animal = animal;
        this.age = age;
    }

    public String getAnimal() {
        return animal;
    }

    public int getId() {
        return id;
    }

    public void setId(int id) {
        this.id = id;
    }

    public String getName() {
        return name;
    }

    public void setName(String name) {
        this.name = name;
    }

    public int getAge() {
        return age;
    }

    public void setAge(int age) {
        this.age = age;
    }

    public void setAnimal(String animal) {
        this.animal = animal;
    }
}
