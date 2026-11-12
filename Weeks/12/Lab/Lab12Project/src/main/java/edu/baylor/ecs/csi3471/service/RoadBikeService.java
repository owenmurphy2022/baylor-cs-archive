package edu.baylor.ecs.csi3471.service;

import edu.baylor.ecs.csi3471.bicycle.Bicycle;
import edu.baylor.ecs.csi3471.bicycle.RoadBike;

public class RoadBikeService extends BasicService {

    @Override
    public void accept(Bicycle bicycle) {
        System.out.println("fixing RoadBike");
    }

    public void accept(RoadBike roadBike) {
        System.out.println("fixing RoadBike");
    }
}
