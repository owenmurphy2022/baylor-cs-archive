package edu.baylor.ecs.csi3471.menuBar;

import edu.baylor.ecs.csi3471.ui.Table;
import edu.baylor.ecs.csi3471.thread.CountThread;
import edu.baylor.ecs.csi3471.thread.DebtThread;
import edu.baylor.ecs.csi3471.thread.EarningsThread;
import edu.baylor.ecs.csi3471.universities.University;

import javax.swing.*;

public class Report {

    public static JComboBox<String> stateList = new JComboBox<>();

    public static void addListener() {
        stateList.addActionListener(e -> {
            String state = (String)stateList.getSelectedItem();

            CountThread countThread = new CountThread(state);
            DebtThread debtThread = new DebtThread(state);
            EarningsThread earningsThread = new EarningsThread(state);

            countThread.start();
            debtThread.start();
            earningsThread.start();
        });
    }

    public static JMenuItem reportButton() {
        JMenuItem report = new JMenuItem("Report");

        report.addActionListener(ButtonListener.getReportButton());

        return report;
    }

    public static void customizeReport(JMenuBar menuBar) {
        JMenu menu = new JMenu("Report");
        menu.getAccessibleContext().setAccessibleDescription("Basic");
        menuBar.add(menu);

        // create "Report button
        menu.add(reportButton());
    }

    public static JComboBox<String> getStateComboBox() { return stateList; }

    public static void initializeStateComboBox() {

        stateList.addItem("--");

        for (University university : Table.universities) {
            if (((DefaultComboBoxModel<String>)stateList.getModel()).getIndexOf(university.getAbbr()) < 0) { stateList.addItem(university.getAbbr()); }
        }

        addListener();
    }
}
