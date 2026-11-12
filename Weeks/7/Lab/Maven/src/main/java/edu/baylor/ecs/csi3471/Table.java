package edu.baylor.ecs.csi3471;


import javax.swing.*;
import javax.swing.table.DefaultTableModel;
import javax.swing.table.TableModel;
import javax.swing.table.TableRowSorter;
import java.awt.*;
import java.io.IOException;
import java.io.InputStream;
import java.util.Set;
import java.util.logging.LogManager;
import java.util.logging.Logger;

public class Table {

    public static Set<Animal> animalSet;

    static int deleteButtonColumn = 7;
    static int editButtonColumn = 8;
    static int numEditableColumns = 7;

    public enum TableButtons{ADD, EDIT, DELETE}
    public static JTable table;

    public static String[] colNames = {"Animal", "ID", "Name", "Age", "Weight", "Breed",
            "Color", "Delete", "Edit"};

    public static Logger logger = Logger.getLogger("Lab 7");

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

    public static JTable createUI() {

        // create the table model
        final DefaultTableModel tableModel = new DefaultTableModel();


        // create table
        table = new JTable(tableModel);
        table.setSize(new Dimension(1200, 700));
        table.setFillsViewportHeight(true);


        for (String str : Table.colNames) {
            tableModel.addColumn(str);
        }

        // create new edit & delete button
        Action delete = ButtonAction.getDeleteButton();
        Action edit = ButtonAction.getEditButton();

        // add delete & edit buttons to table
        new ButtonColumn(table, delete, deleteButtonColumn);
        new ButtonColumn(table, edit, editButtonColumn);

        return table;
    }

    public static void updateTotalNumberLines() {
        numLinesLabelCalculate.setText(Integer.toString(table.getRowCount()));
    }

    public static void updateNumberFilteredLines() {
        numFilteredLines.setText(Integer.toString(table.getRowCount()));
    }

    public static void setNumberFilterLinesToZero() {
        numFilteredLines.setText("0");
    }


    public static void addToTable(String []args, String value) {

        switch (args[0].toUpperCase()) {
            case "PIG":
                args[4] = value;
                break;
            case "DOG":
                args[5] = value;
                break;
            case "CAT":
                args[6] = value;
                break;
        }

        ((DefaultTableModel)Table.table.getModel()).addRow(args);

    }

    public static void addAnimal(String []args) {
        switch (args[0].toUpperCase()) {
            case "DOG":
                Table.animalSet.add(new Dog(args[0],
                        Integer.parseInt(args[1]), args[2],
                        Integer.parseInt(args[3]), args[5]));
                break;
            case "CAT":
                Table.animalSet.add(new Cat(args[0],Integer.parseInt(args[1]),
                        args[2], Integer.parseInt(args[3]), args[6]));
                break;
            case "PIG":
                Table.animalSet.add(new Pig(args[0],
                        Integer.parseInt(args[1]), args[2],
                        Integer.parseInt(args[3]), Double.parseDouble(args[4])));
                break;
            default:
                Table.animalSet.add(new Animal(args[0],
                        Integer.parseInt(args[1]), args[2],
                        Integer.parseInt(args[3])));
                break;
        }
    }
}
