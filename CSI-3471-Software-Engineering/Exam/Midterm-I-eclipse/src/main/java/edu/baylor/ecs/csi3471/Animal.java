package edu.baylor.ecs.csi3471;

import java.util.ArrayList;
import java.util.List;

public class Animal {

    private int     id;
    private String  name;
    private String  animal;
    private int     age;

    Animal(String animal, int id, String name, int age) {
        this.name = name;
        this.id = id;
        this.animal = animal;
        this.age = age;
    }

    public List<String> produceFields() {

        List<String> list = new ArrayList<String>();
        list.add(this.animal);
        list.add(Integer.toString(this.id));
        list.add(this.name);
        list.add(Integer.toString(this.age));

        return list;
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
