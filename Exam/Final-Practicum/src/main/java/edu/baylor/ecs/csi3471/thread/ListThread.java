package edu.baylor.ecs.csi3471.thread;

import edu.baylor.ecs.csi3471.menuBar.Report;

import javax.swing.*;
import java.util.ArrayList;
import java.util.List;

public class ListThread extends Thread {

    private static List<String> states = null;

    public ListThread() { states = new ArrayList<>(); }

    public static List<String> getStates() { return states; }

    public void run() {

        JComboBox<String> box = Report.getStateComboBox();
        int size = box.getItemCount();
        for (int i = 0; i < size; i++) {
            states.add(box.getItemAt(i));
        }
    }
}

