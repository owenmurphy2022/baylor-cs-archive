package edu.baylor.ecs.csi3471.thread;

import edu.baylor.ecs.csi3471.ui.Table;
import edu.baylor.ecs.csi3471.ui.Window;
import edu.baylor.ecs.csi3471.universities.University;

public class CountThread extends Thread {

    private String state;
    private int count;
    private Integer countExt;

    public CountThread(String state) {
        this.state = state;
        this.count = 0;
        countExt = 0;
    }

    public void setCountExt(Integer countExt) { this.countExt = countExt; }

    public int getCount() { return count; }

    public void run() {

        for(University university : Table.universities) {
            if (university.getAbbr().equals(this.state)) { count++; }
        }
        countExt = count;

        if (Window.textFields[0] != null) { Window.textFields[0].setText(Integer.toString(count)); }
    }
}
