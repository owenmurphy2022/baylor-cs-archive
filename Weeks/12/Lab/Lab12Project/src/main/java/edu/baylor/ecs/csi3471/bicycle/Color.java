package edu.baylor.ecs.csi3471.bicycle;

public enum Color {

    RED("RED", 1), // none
    ORANGE("ORANGE", 2),
    YELLOW("YELLOW", 3),
    GREEN("GREEN", 4),
    BLUE("BLUE", 5),
    INDIGO("INDIGO", 6),
    VIOLET("VIOLET", 7);

    private String colorName;
    private int identifier;

    public String getColorName() { return colorName; }
    public int getIdentifier() { return identifier; }

    Color(String colorName, int i) { this.colorName = colorName; }
}
