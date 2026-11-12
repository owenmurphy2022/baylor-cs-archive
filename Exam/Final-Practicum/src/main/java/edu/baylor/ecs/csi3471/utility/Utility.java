package edu.baylor.ecs.csi3471.utility;

public class Utility {

    public static double round(double value, int places) {
        if (places < 0) { throw new IllegalArgumentException(); }

        long factor = (long) Math.pow(10, places);
        value = value * factor;
        long tmp = Math.round(value);
        return (double) tmp / factor;
    }

    public static boolean determineIfNumber(String str) {
        try {
            Double.parseDouble(str);
            return true;
        } catch (NumberFormatException e) { return false; }
    }
}
