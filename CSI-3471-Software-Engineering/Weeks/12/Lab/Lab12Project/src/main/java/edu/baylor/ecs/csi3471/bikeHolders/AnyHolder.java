package edu.baylor.ecs.csi3471.bikeHolders;

import edu.baylor.ecs.csi3471.bicycle.Bicycle;

public class AnyHolder<T> {

    private Bicycle bicycle;

    public AnyHolder(Bicycle bicycle) {
        this.bicycle = bicycle;
    }

    public Bicycle getBicycle() {
        return bicycle;
    }

    public void setBicycle(Bicycle bicycle) {
        this.bicycle = bicycle;
    }
}
