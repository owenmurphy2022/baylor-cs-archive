package edu.baylor.ecs.csi3471;


import javax.swing.*;
import javax.swing.event.*;
import javax.swing.table.DefaultTableModel;
import javax.swing.table.TableModel;
import javax.swing.table.TableRowSorter;
import java.awt.*;
import java.awt.event.ComponentEvent;
import java.awt.event.ComponentListener;
import java.io.IOException;
import java.io.InputStream;
import java.util.Set;
import java.util.logging.LogManager;
import java.util.logging.Logger;

public class Table {

    public static Set<Animal> animalSet;
    static int deleteButtonColumn = 7;
    static int editButtonColumn = 8;
    static int numFilter = 4;
    public enum TableButtons{ADD, EDIT, DELETE}
    static  JTable table;
    static int numEditableColumns = 7;

    public static String[] colNames = {"Animal", "ID", "Name", "Age", "Weight", "Breed",
            "Color", "Delete", "Edit"};

    public static Logger logger = Logger.getLogger("Lab 7");

    static String totalLinesLabel = "total number of lines is: ";

    static JLabel numLinesLabelCalculate;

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

    public static void createUI(final JFrame frame) {

        // create the table model
        final DefaultTableModel tableModel = new DefaultTableModel();

        // create the table row sorter
        TableRowSorter<TableModel> sorter = new TableRowSorter<TableModel>(tableModel);

        // create table
        table = new JTable(tableModel);
        table.setSize(new Dimension(1200, 700));
        table.setFillsViewportHeight(true);
        table.setRowSorter(sorter);

        // request file type, populate the table from the values read in from file
        //FileHandler.createEmptyTable(tableModel);
        //FileHandler.populateTable(tableModel, Window.FileExtension.CSV);

        for (String str : Table.colNames) {
            tableModel.addColumn(str);
        }

        // Create the scroll pane and add the table to it.
        JScrollPane scrollPane = new JScrollPane(table);

        // create new edit & delete button
        Action delete = ButtonAction.getDeleteButton();
        Action edit = ButtonAction.getEditButton();

        // add delete & edit buttons to table
        new ButtonColumn(table, delete, deleteButtonColumn);
        new ButtonColumn(table, edit, editButtonColumn);

        // Add the scroll pane to this panel.
        frame.getContentPane().add(scrollPane, BorderLayout.CENTER);

        // create & add menu bar and "Add Item" button to frame
        JMenuBar menuBar = new JMenuBar();
        Menu.customizeMenu(menuBar);

        frame.setJMenuBar(menuBar);

        JPanel filterPanel = new JPanel(new FlowLayout(FlowLayout.LEADING));

        Filter.populateFilter(numFilter, filterPanel, sorter);

        frame.add(filterPanel, BorderLayout.NORTH);

        JPanel numLinesPanel = new JPanel(new GridLayout(1, 2));
        JLabel numLinesLabel = new JLabel(Table.totalLinesLabel);
        numLinesLabelCalculate = new JLabel("0");

        numLinesPanel.add(numLinesLabel);
        numLinesPanel.add(numLinesLabelCalculate);
        frame.add(numLinesPanel, BorderLayout.SOUTH);
    }

    public static void updateTotalNumberLines() {
        numLinesLabelCalculate.setText(Integer.toString(table.getRowCount()));
    }

    public static void createWindow() {

        JFrame frame = new JFrame("Table");
        frame.setDefaultCloseOperation(JFrame.EXIT_ON_CLOSE);
        frame.setSize(new Dimension(1200, 700));

        createUI(frame);

        frame.setVisible(true);
    }

    public static void main(String[] args) {
        createWindow();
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
