/*
file: ModelSettings.java
author: Owen Murphy
assignment title: Java Lab 5.1
due date: 09/22/2020
 */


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

    // unique identifier
    private static int identifier = 1;

    private String  model = null;
    private String  transmission = null;
    private double  volume;
    private int     year;
    private int     id;
    private MPG     mpg = null;

    public MPG getMpg() { return mpg; }

    public String getModel() { return model; }

    public String getTransmission() { return transmission; }

    public double getVolume() { return volume; }

    public int getYear() { return year; }

    public int getId() { return id; }

    public void setModel(String model) { this.model = model; }

    public void setTransmission(String transmission) { this.transmission = transmission; }

    public void setVolume(double volume) { this.volume = volume; }

    public void setYear(int year) { this.year = year; }

    public void setMpg(String [] line) {
        this.mpg = new MPG();

        this.mpg.setCity(Integer.parseInt(line[0]));
        this.mpg.setAve(Integer.parseInt(line[1]));
        this.mpg.setHwy(Integer.parseInt(line[5]));
    }

    @Override
    public boolean equals(Object o) {
        if (this == o) return true;
        if (o == null || getClass() != o.getClass()) return false;
        ModelSettings that = (ModelSettings) o;
        return Double.compare(that.volume, volume) == 0 &&
                year == that.year &&
                Objects.equals(model, that.model) &&
                Objects.equals(transmission, that.transmission);
    }

    @Override
    public int hashCode() { return Objects.hash(model, transmission, volume, year); }

    @Override
    public String toString() {
        return  model +
                ", " + transmission +
                ", " + volume +
                ", " + year +
                ", " + id +
                ", " + mpg.toString() +
                '}';
    }

    public ModelSettings() {
        this.id = ModelSettings.identifier++;
    }

    public ModelSettings(String [] line) {
        this();

        setMpg(line);

        if (!line[8].equals("")) {
            this.transmission = line[8];
        }

        if (!line[3].equals("")) {
            this.volume = Double.parseDouble(line[3]);
        }

        if (!line[10].equals("")) {
            this.year = Integer.parseInt(line[10]);
        }

        if (!line[7].equals("")) {
            this.model = line[7];
        }
    }

    public int compareTo(ModelSettings o1) {
        if (this.year == o1.getYear()) {
            return this.model.compareTo(o1.getModel());
        } else {
            return (this.year < o1.getYear()) ? 1 : 0;
        }
    }
}
