package edu.baylor.ecs.csi3471.bicycle;

import edu.baylor.ecs.csi3471.car.BicycleVisitor;
import edu.baylor.ecs.csi3471.service.BasicService;

public class Bicycle {
    public int cadence;
    public int gear;
    public int speed;
    public Color color;

    public Bicycle(int startCadence, int startSpeed, int startGear) {
        gear = startGear;
        cadence = startCadence;
        speed = startSpeed;
    }

    public void setCadence(int newValue) {
        cadence = newValue;
    }

    public void setGear(int newValue) {
        gear = newValue;
    }

    public void applyBrake(int decrement) {
        speed -= decrement;
    }

    public void speedUp(int increment) {
        speed += increment;
    }

    public void printDescription(){
        System.out.println("\nBike is " + "in gear " + this.gear
                + " with a cadence of " + this.cadence +
                " and travelling at a speed of " + this.speed + ". ");
    }


    public void visit(BasicService bs) {
        bs.accept(this);
    }

    public void visit(BicycleVisitor servis) {
        servis.accept(this); // i v dalsich tridach
    }

    public Color getColor() {
        return color;
    }

    public void setColor(Color color) {
        this.color = color;
    }
}
