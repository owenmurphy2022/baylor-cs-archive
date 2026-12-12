package edu.baylor.ecs.csi3471;

import java.util.List;

public class Dog extends Animal {

    String breed;

    public Dog(String animal, int id, String name, int age, String breed) {
        super(animal, id, name, age);
        this.breed = breed;
    }

    @Override
    public List<String> produceFields() {

        List<String> list = super.produceFields();
        list.add(breed);

        return list;
    }

    public String getBreed() {
        return breed;
    }

    public void setBreed(String breed) {
        this.breed = breed;
    }
}
