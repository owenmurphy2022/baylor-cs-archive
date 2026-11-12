package edu.baylor.ecs.csi3471;

import java.util.List;

public class Pig extends Animal {

    double weight;

    Pig(String animal, int id, String name, int age, double weight) {
        super(animal, id, name, age);
        this.weight = weight;
    }

    @Override
    public List<String> produceFields() {

        List<String> list = super.produceFields();
        list.add(Double.toString(this.weight));

        return list;
    }

    public double getWeight() {
        return weight;
    }

    public void setWeight(double weight) {
        this.weight = weight;
    }
}
