package edu.baylor.ecs.csi3471;

import java.util.Arrays;
import java.util.List;

public class Cat extends Animal {

    String color;

    public Cat(String animal, int id, String name, int age, String color) {
        super(animal, id, name, age);
        this.color = color;
    }

    @Override
    public List<String> produceFields() {

        List<String> list = super.produceFields();
        list.add(color);

        return list;
    }

    public String getColor() {
        return color;
    }

    public void setColor(String color) {
        this.color = color;
    }
}
