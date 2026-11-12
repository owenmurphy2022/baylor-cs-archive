package edu.baylor.ecs.csi3471.thread;

import edu.baylor.ecs.csi3471.ui.Table;
import edu.baylor.ecs.csi3471.ui.Window;
import edu.baylor.ecs.csi3471.universities.University;
import edu.baylor.ecs.csi3471.utility.Utility;

import java.text.DecimalFormat;
import java.util.HashSet;
import java.util.Set;

public class EarningsThread extends Thread {

    private String state;
    private double averageEarnings;

    public EarningsThread(String state) {
        this.state = state;
        averageEarnings = 0;
    }

    public void run() {

        Set<String> uniCount = new HashSet<>();

        for (University university : Table.universities) {
            if (university.getAbbr().equals(state)) {
                averageEarnings += university.getMd_earn();
                uniCount.add(university.getName());
            }
        }
        DecimalFormat decimalFormat = new DecimalFormat("#.00");
        decimalFormat.setGroupingUsed(true);
        decimalFormat.setGroupingSize(3);

        averageEarnings = averageEarnings / uniCount.size();
        Window.textFields[1].setText("$" + decimalFormat.format(Utility.round(averageEarnings, 2)));
    }
}
