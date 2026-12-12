/*
file: Make.java
author: Owen Murphy
assignment title: Java Lab 5.1
due date: 09/22/2020
 */


package edu.baylor.ecs.csi3471;

import java.util.*;

public class Make implements Comparable<Make> {

    private static int identifier = 1;

    private String  makeName;
    private int     id;
    private Set<ModelSettings> modelSettingSet;

    public String getMakeName() {
        return makeName;
    }

    public Make() {
        this.id = Make.identifier++;
    }

    public Make(String [] args) {
        this();
        this.makeName = args[6];
        this.modelSettingSet = new TreeSet<>();
        this.modelSettingSet.add(new ModelSettings(args));
    }

    public Set<ModelSettings> getSettings() { return modelSettingSet; }

    public void setSettings(Set<ModelSettings> settings) { this.modelSettingSet = settings; }

    @Override
    public boolean equals(Object o) {
        if (this == o) return true;
        if (o == null || getClass() != o.getClass()) return false;
        Make make = (Make) o;
        return Objects.equals(makeName, make.makeName) &&
                Objects.equals(modelSettingSet, make.modelSettingSet);
    }

    @Override
    public int hashCode() { return Objects.hash(makeName, modelSettingSet); }


    public Set<Make> creatorPattern(String[] line, Set<Make> makes) {
        final boolean contains = false;

        if (!makes.contains(this)) {
            makes.add(this);

            //System.out.println(this);
        } else {

            ModelSettings s = new ModelSettings(line);
            boolean done = false;

            for (Iterator<Make> it = makes.iterator(); it.hasNext() && !done ;) {
                Make m = it.next();
                if (m.getMakeName().equals(this.makeName)) {
                    boolean added = m.modelSettingSet.add(s);
                    //System.out.println(added + " -> " + modelSettingSet.size());
                    done = true;
                }
            }
        }
        return makes;
    }

    @Override
    public String toString() {
        return "Make{" +
                "makeName='" + makeName + '\'' +
                ", id=" + id +
                ", modelSettingSet=" + modelSettingSet +
                '}';
    }

    @Override
    public int compareTo(Make m2) {
        return this.makeName.compareTo(m2.getMakeName());
    }
}

