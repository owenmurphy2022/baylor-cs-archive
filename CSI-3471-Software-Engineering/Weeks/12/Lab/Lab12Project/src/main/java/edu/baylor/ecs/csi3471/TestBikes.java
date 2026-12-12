package edu.baylor.ecs.csi3471;

import edu.baylor.ecs.csi3471.bicycle.Bicycle;
import edu.baylor.ecs.csi3471.bicycle.MountainBike;
import edu.baylor.ecs.csi3471.bicycle.RoadBike;
import edu.baylor.ecs.csi3471.car.AnyHolderCar;
import edu.baylor.ecs.csi3471.car.Car;
import edu.baylor.ecs.csi3471.service.BasicService;
import edu.baylor.ecs.csi3471.service.MountainBikeService;
import edu.baylor.ecs.csi3471.service.RoadBikeService;

public class TestBikes {
    public static void main(String[] args) {
        Bicycle bike01, bike02, bike03;

        bike01 = new Bicycle(20, 10, 1);
        bike02 = new MountainBike(20, 10, 5, "Dual");
        bike03 = new RoadBike(40, 20, 8, 23);

        // these prints are making use of Dynamic Binding, the idea that the method
        // call is bounded to the method body at runtime
        bike01.printDescription();
        bike02.printDescription();
        bike03.printDescription();

        BasicService service1 = new BasicService();
        BasicService service2 = new MountainBikeService();
        BasicService service3 = new RoadBikeService();

        System.out.println("\nSingle dispatch:");
        service1.accept(bike01);
        service2.accept(bike02);
        service3.accept(bike03);

        System.out.println("\nTesting .accept()");
        Bicycle bike = new MountainBike(20, 10, 5, "Dual");
        bike.printDescription();
        MountainBikeService mountainBikeService = new MountainBikeService();
        mountainBikeService.accept(bike);

        System.out.println("\ntesting bike.visit()");

        // calling virtual method in context of a MountainBike
        bike.visit(mountainBikeService);

        System.out.println("\nDouble dispatch:");
        bike01.visit(service1);
        bike02.visit(service2);
        bike03.visit(service3);

        System.out.println("\nTesting Car class");
        Bicycle bike04 = new Bicycle(20, 10, 1);
        Car car = new Car();
        car.accept(bike01);
        car.accept(bike01);
        car.accept(bike03);
        car.accept(bike04);
        car.accept(bike01); // test if it only accepts 4 cars, the max

        System.out.println("\nTesting AnyHolderCar class");
        AnyHolderCar anyHolderCar = new AnyHolderCar();
        anyHolderCar.accept(bike01);
        anyHolderCar.accept(bike02);
        anyHolderCar.accept(bike03);
        anyHolderCar.accept(bike04);
        anyHolderCar.accept(bike01); // should output "Too full"
    }
}
