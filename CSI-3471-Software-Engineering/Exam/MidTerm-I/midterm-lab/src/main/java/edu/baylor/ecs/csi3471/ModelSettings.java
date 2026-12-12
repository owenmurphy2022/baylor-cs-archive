package edu.baylor.ecs.csi3471;

import java.util.Objects;

public class ModelSettings implements Comparable<ModelSettings> {

    public static class MPG {

        private int city, ave, hwy;

        public void setCity(int city) { this.city = city; }

        public void setAve(int ave) { this.ave = ave; }

        public void setHwy(int hwy) { this.hwy = hwy; }

        public int getCity() { return city; }

        public int getAve() { return ave; }

        public int getHwy() { return hwy; }

        @Override
        public String toString() {

            return "MPG[" +
                    "city='" + city + '\'' +
                    ", ave='" + ave + '\'' +
                    ", hwy='" + hwy +
                    ']';
        }
    }

    private static int  identifier = 1;
    private MPG         mpg = null;
    private int         id;


    private String transmission = null;
    private String fuelType = null;
    private String model = null;
    private double volume;
    private int    cylinders;
    private String vClass = null;
    private int    year;

    public static int getIdentifier() { return identifier; }

    public MPG getMpg() { return mpg; }

    public int getId() { return id; }

    public String getTransmission() { return transmission; }

    public String getFuelType() { return fuelType; }

    public String getModel() { return model; }

    public double getVolume() { return volume; }

    public int getCylinders() { return cylinders; }

    public String getvClass() { return vClass; }

    public int getYear() { return year; }

    public static void setIdentifier(int identifier) {
        ModelSettings.identifier = identifier;
    }

    public void setTransmission(String transmission) { this.transmission = transmission; }

    public void setFuelType(String fuelType) { this.fuelType = fuelType; }

    public void setModel(String model) { this.model = model; }

    public void setVolume(double volume) { this.volume = volume; }

    public void setCylinders(int cylinders) { this.cylinders = cylinders; }

    public void setvClass(String vClass) { this.vClass = vClass; }

    public void setYear(int year) { this.year = year; }

    public void setMpg(String[] line) {
        this.mpg = new MPG();

        this.mpg.setCity(Integer.parseInt(line[0]));
        this.mpg.setHwy(Integer.parseInt(line[5]));
        this.mpg.setAve(Integer.parseInt(line[1]));
    }

    @Override
    public String toString() {
        return "ModelSettings{" +
                "mpg=" + mpg +
                ", id=" + id +
                ", transmission='" + transmission + '\'' +
                ", fuelType='" + fuelType + '\'' +
                ", model='" + model + '\'' +
                ", volume=" + volume +
                ", cylinders=" + cylinders +
                ", vClass='" + vClass + '\'' +
                ", year=" + year +
                '}';
    }

    public ModelSettings() {
        this.id = ModelSettings.identifier++;
    }

    public ModelSettings(String [] line) {
        this();

        setMpg(line);

        if (!line[2].equals("")) {
            this.cylinders = Integer.parseInt(line[2]);
        }

        if (!line[3].equals("")) {
            this.volume = Double.parseDouble(line[3]);
        }

        if (!line[4].equals("")) {
            this.fuelType = line[4];
        }

        if (!line[7].equals("")) {
            this.model = line[7];
        }

        if (!line[8].equals("")) {
            this.transmission = line[8];
        }

        if (!line[9].equals("")) {
            this.vClass = line[9];
        }

        if (!line[10].equals("")) {
            this.year = Integer.parseInt(line[10]);
        }
    }

    @Override
    public boolean equals(Object o) {
        if (this == o) return true;
        if (o == null || getClass() != o.getClass()) return false;
        ModelSettings that = (ModelSettings) o;
        return Double.compare(that.volume, volume) == 0 &&
                year == that.year &&
                Objects.equals(transmission, that.transmission) &&
                Objects.equals(model, that.model);
    }

    @Override
    public int hashCode() {
        return Objects.hash(transmission, model, volume, year);
    }

    public int compareTo(ModelSettings o1) {
        if (this.year == o1.getYear()) {
            return this.model.compareTo(o1.getModel());
        } else {
            return (this.year < o1.getYear()) ? 1 : 0;
        }
    }
}
