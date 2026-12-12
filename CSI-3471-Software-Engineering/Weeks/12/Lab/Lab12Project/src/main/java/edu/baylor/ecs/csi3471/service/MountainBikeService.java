package edu.baylor.ecs.csi3471.service;

import edu.baylor.ecs.csi3471.bicycle.Bicycle;
import edu.baylor.ecs.csi3471.bicycle.MountainBike;

public class MountainBikeService extends BasicService {

    @Override
    public void accept(Bicycle bicycle) { System.out.println("fixing MountainBike"); }

    public void accept(MountainBike mountainBike) {
        System.out.println("fixing MountainBike");
    }
}
