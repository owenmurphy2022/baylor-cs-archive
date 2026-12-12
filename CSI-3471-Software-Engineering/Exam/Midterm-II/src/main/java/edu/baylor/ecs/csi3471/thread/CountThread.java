package edu.baylor.ecs.csi3471.thread;

import edu.baylor.ecs.csi3471.ui.Table;
import edu.baylor.ecs.csi3471.ui.Window;
import edu.baylor.ecs.csi3471.universities.University;

public class CountThread extends Thread {

    private String state;
    private int count;

    public CountThread(String state) {
        this.state = state;
        this.count = 0;
    }

    public int getCount() { return count; }

    public void run() {

        for(University university : Table.universities) {
            if (university.getAbbr().equals(this.state)) { count++; }
        }

        Window.textFields[0].setText(Integer.toString(count));
    }
}
