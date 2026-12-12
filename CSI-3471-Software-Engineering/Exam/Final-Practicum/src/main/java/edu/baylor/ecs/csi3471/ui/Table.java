package edu.baylor.ecs.csi3471.ui;


import edu.baylor.ecs.csi3471.menuBar.ButtonListener;
import edu.baylor.ecs.csi3471.newtwork.Protocol;
import edu.baylor.ecs.csi3471.universities.University;
import edu.baylor.ecs.csi3471.utility.Utility;

import javax.swing.*;
import javax.swing.table.DefaultTableModel;
import java.awt.*;
import java.io.IOException;
import java.io.InputStream;
import java.util.logging.LogManager;
import java.util.logging.Logger;
import java.util.List;

public class Table {

    public static List<University> universities = Protocol.universities;

    public static List<University> getUniversities() {
        return universities;
    }

    static int deleteButtonColumn = 7;
    static int editButtonColumn = 8;
    public static int numEditableColumns = 7;
    public static int editCurrentRow;

    public enum TableButtons{ADD, EDIT, DELETE}
    public static JTable table;

    public static String[] colNames = {"Id", "Name", "City", "Abbrev", "URL",
                                        "MD Earn", "Grad Debt", "Delete", "Edit"};

    public static Logger logger = Logger.getLogger("Practicum");

    public static String totalLinesLabel = "total number of lines is: ";
    public static String filterLinesLabel = "Number Filtered Lines is: ";

    public static JLabel numLinesLabelCalculate;
    public static JLabel numFilteredLines;

    static {
        try {
            InputStream configFile = Table.class.getClassLoader().getResourceAsStream("logger.properties");
            LogManager.getLogManager().readConfiguration(configFile);
            assert configFile != null;
            configFile.close();
        } catch (IOException ex) {
            System.out.println("WARNING: Could not open configuration file");
            System.out.println("WARNING: Logging not configured (console output only)");
        }
        logger.info("starting the app");
    }

    public static JTable getTable() {
        // create the table model
        final DefaultTableModel tableModel = new DefaultTableModel();

        // create table
        table = new JTable(tableModel);
        table.setSize(new Dimension(1200, 700));
        table.setFillsViewportHeight(true);

        for (String str : Table.colNames) { tableModel.addColumn(str); }

        // create new edit & delete button
        Action delete = ButtonListener.getDeleteButton();
        Action edit = ButtonListener.getEditButton();

        // add delete & edit buttons to table
        new ButtonColumn(table, delete, deleteButtonColumn);
        new ButtonColumn(table, edit, editButtonColumn);

        return table;
    }

    public static void updateTotalNumberLines() { numLinesLabelCalculate.setText(Integer.toString(table.getRowCount())); }

    public static void updateNumberFilteredLines() { numFilteredLines.setText(Integer.toString(table.getRowCount())); }

    public static void setNumberFilterLinesToZero() { numFilteredLines.setText("0");}

    public static void addToTable(String []args) {
        String []str = {args[0], args[1], args[2], args[3], args[4], args[5], args[6],
        "Edit", "Delete"};

        if (!Utility.determineIfNumber(args[5])) { str[5] = " "; }

        if (!Utility.determineIfNumber(args[6])) { str[6] = " "; }

        ((DefaultTableModel)Table.table.getModel()).addRow(str);
    }

    public static void addUniversity(String []args) {

        University university = new University(Integer.parseInt(args[0]), args[1], args[2], args[3], args[4]);

        if (Utility.determineIfNumber(args[5])) { university.setMd_earn(Integer.parseInt(args[5])); }

        if (Utility.determineIfNumber(args[6])) { university.setGrad_debt(Double.parseDouble(args[6])); }

        Table.universities.add(university);
    }
}
