package edu.baylor.ecs.csi3471.bicycle;

import edu.baylor.ecs.csi3471.car.BicycleVisitor;
import edu.baylor.ecs.csi3471.service.BasicService;

public class MountainBike extends Bicycle {

    /** indicates type of suspension it has, can either be front or dual */
    private String suspension;

    /**
     *
     * @param startCadence
     * @param startSpeed
     * @param startGear
     * @param suspensionType
     */
    public MountainBike(int startCadence, int startSpeed, int startGear, String suspensionType) {
        super(startCadence, startSpeed, startGear);
        this.setSuspension(suspensionType);
    }

    /**
     *
     * @return the suspension attribute of the MountainBike
     */
    public String getSuspension() {
        return this.suspension;
    }

    /**
     *
     * @param suspensionType sets attribute to parameter passed in
     */
    public void setSuspension(String suspensionType) {
        this.suspension = suspensionType;
    }

    @Override
    public void printDescription(){
        System.out.println("\nMountain bike is " + "in gear " + this.gear
                + " with a cadence of " + this.cadence +
                " and travelling at a speed of " + this.speed +
                " with a " + this.suspension + " suspension.");
    }

    public void visit(BasicService bs) {
        bs.accept(this);
    }

    public void visit(BicycleVisitor servis) {
        servis.accept(this); // i v dalsich tridach
    }
}

