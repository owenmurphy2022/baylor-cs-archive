package edu.baylor.ecs.csi3471;


import javax.swing.*;
import javax.swing.table.DefaultTableModel;
import javax.swing.table.TableModel;
import javax.swing.table.TableRowSorter;
import java.awt.*;
import java.util.Set;

public class SetUpTable{

    static Set<Animal> animalSet;
    static int deleteButtonColumn = 7;
    static int editButtonColumn = 8;
    static int numFilter = 4;
    public enum TableButtons{EDIT, DELETE}

    public static void createUI(final JFrame frame) {

        // create the table model
        final DefaultTableModel tableModel = new DefaultTableModel();

        // create the table row sorter
        TableRowSorter<TableModel> sorter = new TableRowSorter<TableModel>(tableModel);

        // create table
        final JTable table = new JTable(tableModel);
        table.setSize(new Dimension(1200, 700));
        table.setFillsViewportHeight(true);
        table.setRowSorter(sorter);

        // request file type, populate the table from the values read in from file
        ChooseFile.populateTable(tableModel, WindowCreator.FileExtension.CSV);


        // Create the scroll pane and add the table to it.
        JScrollPane scrollPane = new JScrollPane(table);

        // create new edit & delete button
        Action delete = Menu.getEditDeleteButton(TableButtons.DELETE);
        Action edit = Menu.getEditDeleteButton(TableButtons.EDIT);

        // add delete & edit buttons to table
        new ButtonColumn(table, delete, deleteButtonColumn);
        new ButtonColumn(table, edit, editButtonColumn);

        // Add the scroll pane to this panel.
        frame.getContentPane().add(scrollPane, BorderLayout.CENTER);

        // create & add menu bar and "Add Item" button to frame
        JMenuBar menuBar = new JMenuBar();
        Menu.customizeMenu(tableModel, table, menuBar);

        frame.setJMenuBar(menuBar);

        JPanel panel = new JPanel(new FlowLayout(FlowLayout.LEADING));

        Filter.populateFilter(numFilter, panel, sorter);

        frame.add(panel, BorderLayout.NORTH);
    }

    public static void createWindow() {

        JFrame frame = new JFrame("Table");
        frame.setDefaultCloseOperation(JFrame.EXIT_ON_CLOSE);
        frame.setSize(new Dimension(1200, 700));

        createUI(frame);

        frame.pack();
        frame.setVisible(true);
    }

    public static void main(String[] args) {
        createWindow();
    }
}
