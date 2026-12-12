package edu.baylor.ecs.csi3471.bicycle;

import edu.baylor.ecs.csi3471.car.BicycleVisitor;
import edu.baylor.ecs.csi3471.service.BasicService;

public class RoadBike extends Bicycle {

    /** indicates width of tires in millimeters */
    private int tireWidth;

    /**
     *
     * @param startCadence
     * @param startSpeed
     * @param startGear
     * @param tireWidth
     */
    public RoadBike(int startCadence, int startSpeed, int startGear, int tireWidth) {
        super(startCadence, startSpeed, startGear);
        this.tireWidth = tireWidth;
    }

    /**
     *
     * @return tireWidth in millimeters
     */
    public int getTireWidth() { return tireWidth; }

    /**
     *
     * @param tireWidth sets attribute to parameter passed in
     */
    public void setTireWidth(int tireWidth) { this.tireWidth = tireWidth; }

    @Override
    public void printDescription(){
        System.out.println("\nMountain bike is " + "in gear " + this.gear
                + " with a cadence of " + this.cadence +
                " and travelling at a speed of " + this.speed +
                " with tire width of " + this.tireWidth + " millimeters.");
    }

    public void visit(BasicService bs) {
        bs.accept(this);
    }

    public void visit(BicycleVisitor servis) {
        servis.accept(this); // i v dalsich tridach
    }
}
