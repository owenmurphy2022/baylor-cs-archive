package edu.baylor.ecs.csi3471.car;

import edu.baylor.ecs.csi3471.bicycle.Bicycle;
import edu.baylor.ecs.csi3471.bicycle.MountainBike;
import edu.baylor.ecs.csi3471.bicycle.RoadBike;
import edu.baylor.ecs.csi3471.bikeHolders.BicycleHolder;

import java.util.ArrayList;
import java.util.List;

public class Car implements BicycleVisitor {

    int maxCapacity = 4;
    private List<BicycleHolder> carHolders = new ArrayList<>(maxCapacity);

    @Override
    public void accept(Bicycle b) {
        if (carHolders.size() < maxCapacity) {
            carHolders.add(new BicycleHolder(b));
            System.out.println("Bike mounted");
        } else {
            System.out.println("Too full");
        }
    }

    @Override
    public void accept(MountainBike b) {
        if (carHolders.size() < maxCapacity) {
            carHolders.add(new BicycleHolder(b));
            System.out.println("MountainBike mounted");
        } else {
            System.out.println("Too full");
        }
    }

    @Override
    public void accept(RoadBike b) {
        if (carHolders.size() < maxCapacity) {
            carHolders.add(new BicycleHolder(b));
            System.out.println("RoadBike mounted");
        } else {
            System.out.println("Too full");
        }
    }

    public List<BicycleHolder> getCarHolders() { return carHolders; }

    public void setCarHolders(List<BicycleHolder> carHolders) { this.carHolders = carHolders; }
}
