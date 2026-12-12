package edu.baylor.ecs.csi3471.ui;

import javax.swing.*;
import java.awt.*;

public class LineCount {

    public static JPanel getNumLinesPanel() {
        JPanel numLinesPanel = new JPanel(new GridLayout(2, 2));

        JLabel numLinesLabel = new JLabel(Table.totalLinesLabel);
        Table.numLinesLabelCalculate = new JLabel("0");
        JLabel numFilterLinesLabel = new JLabel(Table.filterLinesLabel);
        Table.numFilteredLines = new JLabel("0");


        numLinesPanel.add(numLinesLabel);
        numLinesPanel.add(Table.numLinesLabelCalculate);
        numLinesPanel.add(numFilterLinesLabel);
        numLinesPanel.add(Table.numFilteredLines);

        return numLinesPanel;
    }
}
