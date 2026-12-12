package edu.baylor.ecs.csi3471;

public class Pig extends Animal {

    double weight;

    Pig(String animal, int id, String name, int age, double weight) {
        super(animal, id, name, age);
        this.weight = weight;
    }

    public double getWeight() {
        return weight;
    }

    public void setWeight(double weight) {
        this.weight = weight;
    }
}
