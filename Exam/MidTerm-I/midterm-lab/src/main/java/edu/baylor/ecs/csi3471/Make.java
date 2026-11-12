package edu.baylor.ecs.csi3471;

import java.util.Iterator;
import java.util.Objects;
import java.util.Set;
import java.util.TreeSet;

public class Make implements Comparable<Make> {

    private static int identifier = 1;

    private String makeName;
    private int id;
    private Set<ModelSettings> modelSettingSet;

    public String getMakeName() { return makeName; }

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

    public Set<Make> creatorPattern(String[] line, Set<Make> makes) {
        final boolean contains = false;

        if (!makes.contains(this)) {

            /* add this.make to the Set of makes (i.e. the make was not in) */
            makes.add(this);

        } else {

            /* make new modelSettings */
            ModelSettings s = new ModelSettings(line);
            boolean done = false;

            /* iterating through all makes */
            for (Iterator<Make> it = makes.iterator(); it.hasNext() && !done ;) {
                Make m = it.next();

                /* if the make name is equal then add the modelSettings */
                if (m.getMakeName().equals(this.makeName)) {

                    //FIXME: reduce to "done"
                    boolean added = m.modelSettingSet.add(s);
                    done = true;
                }
            }
        }
        return makes;
    }

    @Override
    public boolean equals(Object o) {
        if (this == o) return true;
        if (o == null || getClass() != o.getClass()) return false;
        Make make = (Make) o;
        return id == make.id &&
                Objects.equals(makeName, make.makeName) &&
                Objects.equals(modelSettingSet, make.modelSettingSet);
    }

    @Override
    public int hashCode() {
        return Objects.hash(makeName, id, modelSettingSet);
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
        return m2.getMakeName().compareTo(this.makeName);
    }

}
