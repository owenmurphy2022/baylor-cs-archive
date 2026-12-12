package edu.baylor.ecs.csi3471.car;

import edu.baylor.ecs.csi3471.bicycle.Bicycle;
import edu.baylor.ecs.csi3471.bicycle.MountainBike;
import edu.baylor.ecs.csi3471.bicycle.RoadBike;

public interface BicycleVisitor {

    void accept(Bicycle b);
    void accept(MountainBike b);
    void accept(RoadBike b);
}
