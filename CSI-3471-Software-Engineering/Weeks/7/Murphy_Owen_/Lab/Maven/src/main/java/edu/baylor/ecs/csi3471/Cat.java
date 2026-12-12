package edu.baylor.ecs.csi3471;

public class Cat extends Animal {

    String color;

    public Cat(String animal, int id, String name, int age, String color) {
        super(animal, id, name, age);
        this.color = color;
    }

    public String getColor() {
        return color;
    }

    public void setColor(String color) {
        this.color = color;
    }
}
