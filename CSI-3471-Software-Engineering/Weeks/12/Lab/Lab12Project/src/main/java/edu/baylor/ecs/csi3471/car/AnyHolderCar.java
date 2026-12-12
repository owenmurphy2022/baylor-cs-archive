package edu.baylor.ecs.csi3471.car;

import edu.baylor.ecs.csi3471.bicycle.Bicycle;
import edu.baylor.ecs.csi3471.bicycle.MountainBike;
import edu.baylor.ecs.csi3471.bicycle.RoadBike;
import edu.baylor.ecs.csi3471.bikeHolders.AnyHolder;

import java.util.ArrayList;
import java.util.List;

public class AnyHolderCar implements BicycleVisitor {

    int maxCapacity = 4;
    private List<AnyHolder<Bicycle>> carHolders = new ArrayList<>(maxCapacity);

    @Override
    public void accept(Bicycle b) {
        if (carHolders.size() < maxCapacity) {
            carHolders.add(new AnyHolder<Bicycle>(b));
            System.out.println("Bike mounted");
        } else {
            System.out.println("Too full");
        }
    }

    @Override
    public void accept(MountainBike b) {
        if (carHolders.size() < maxCapacity) {
            carHolders.add(new AnyHolder<Bicycle>(b));
            System.out.println("MountainBike mounted");
        } else {
            System.out.println("Too full");
        }
    }

    @Override
    public void accept(RoadBike b) {
        if (carHolders.size() < maxCapacity) {
            carHolders.add(new AnyHolder<Bicycle>(b));
            System.out.println("RoadBike mounted");
        } else {
            System.out.println("Too full");
        }
    }

    public List<AnyHolder<Bicycle>> getCarHolders() {
        return carHolders;
    }

    public void setCarHolders(List<AnyHolder<Bicycle>> carHolders) {
        this.carHolders = carHolders;
    }
}
