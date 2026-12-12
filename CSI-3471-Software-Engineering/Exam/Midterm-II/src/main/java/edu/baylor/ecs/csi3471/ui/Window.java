package edu.baylor.ecs.csi3471.ui;


import edu.baylor.ecs.csi3471.menuBar.ButtonListener;
import edu.baylor.ecs.csi3471.menuBar.Menu;
import edu.baylor.ecs.csi3471.menuBar.Report;

import javax.swing.*;
import javax.swing.table.TableModel;
import javax.swing.table.TableRowSorter;
import java.awt.*;

public class Window {

    public static int mainWindowWidth = 1200;
    public static int mainWindowHeight = 700;
    public static JTextField []textFields;
    public static JDialog reportDialog;

    public static void mainWindow() {
        JFrame frame = new JFrame("Table");
        frame.setDefaultCloseOperation(JFrame.EXIT_ON_CLOSE);
        frame.setSize(new Dimension(mainWindowWidth, mainWindowHeight));

        // Create the scroll pane and add the table to it.
        JScrollPane scrollPane = new JScrollPane(Table.getTable());

        // create & add menu bar and "Add Item" button to frame
        JMenuBar menuBar = new JMenuBar();
        Menu.customizeMenu(menuBar);
        Report.customizeReport(menuBar);

        frame.setJMenuBar(menuBar);

        // create the table row sorter
        TableRowSorter<TableModel> sorter = new TableRowSorter<>(Table.table.getModel());
        Table.table.setRowSorter(sorter);

        // creating the bottom panel
        JPanel bottomPanel = new JPanel();
        bottomPanel.setLayout(new BoxLayout(bottomPanel, BoxLayout.Y_AXIS));

        bottomPanel.add(LineCount.getNumLinesPanel());

        // adding filter to top of JPanel
        frame.add(Filter.getFilterPanel(sorter), BorderLayout.NORTH);

        // Add the scroll pane to this panel.
        frame.getContentPane().add(scrollPane, BorderLayout.CENTER);

        // adding bottom panel
        frame.add(bottomPanel, BorderLayout.SOUTH);

        frame.setVisible(true);
    }

    public static String inputFileNameWindow() { return JOptionPane.showInputDialog("Enter file name:"); }

    public static int deleteConfirmWindow() {
        return JOptionPane.showConfirmDialog(null,"Click to confirm", "Confirmation",
                JOptionPane.YES_NO_OPTION, JOptionPane.QUESTION_MESSAGE);
    }

    public static void add_edit_window(Table.TableButtons tableButtons) {

        String[] labels = {"Id: ", "Name: ", "City: ", "Abbrev: ", "URL: ",
                "MD Earn: ", "Grad Debt: "};

        // setting frame and the panels with grid layout
        final JFrame frame = new JFrame("Input Field");

        JPanel mainPanel = new JPanel();
        mainPanel.setLayout(new BoxLayout(mainPanel, BoxLayout.Y_AXIS));

        JPanel inputGridPanel = new JPanel();
        inputGridPanel.setLayout(new BoxLayout(inputGridPanel, BoxLayout.Y_AXIS));
        JPanel buttonGridPanel = new JPanel(new GridLayout(1, 2));

        // getting labels and text fields ready
        JLabel[] columnLabels = new JLabel[Table.numEditableColumns];
        final JTextField[] colTextFields = new JTextField[Table.numEditableColumns];

        // adding the text field in the
        for (int i = 0; i < Table.numEditableColumns; i++) {
            columnLabels[i] = new JLabel(labels[i], JLabel.CENTER);
            if (tableButtons == Table.TableButtons.ADD) { colTextFields[i] = new JTextField(""); }
            else { colTextFields[i] = new JTextField((Table.table.getValueAt(Table.editCurrentRow, i).toString()).equals(" ") ?
                                "" : Table.table.getValueAt(Table.editCurrentRow, i).toString()); }

            JPanel tempPanel = new JPanel(new GridLayout(1, 2));
            tempPanel.add(columnLabels[i]);
            tempPanel.add(colTextFields[i]);
            inputGridPanel.add(tempPanel);
        }

        JButton saveButton = new JButton("Save");
        JButton cancelButton = new JButton("Cancel");

        saveButton.addActionListener(ButtonListener.getSaveButton(colTextFields, frame, tableButtons));
        cancelButton.addActionListener(ButtonListener.getCancelButton(frame));

        buttonGridPanel.add(saveButton);
        buttonGridPanel.add(cancelButton);
        frame.add(inputGridPanel, BorderLayout.CENTER);
        frame.add(buttonGridPanel, BorderLayout.SOUTH);
        frame.setSize(300, 300);
        frame.setLocationRelativeTo(null);
        frame.getRootPane().setDefaultButton(saveButton);   // default button is save
        frame.setVisible(true);
    }

    public static void reportDialog() {
        JPanel reportPanel = new JPanel();
        reportPanel.setLayout(new GridLayout(2, 4));

        JLabel []labels = {new JLabel("State", JLabel.CENTER), new JLabel("Count",
                JLabel.CENTER), new JLabel("Ave Earnings", JLabel.CENTER),
                new JLabel("Ave Debt", JLabel.CENTER)};
        textFields = new JTextField[]{new JTextField("--"), new JTextField("--"), new JTextField("--")};

        for (JLabel label : labels) { reportPanel.add(label); }

        reportPanel.add(Report.getStateComboBox());
        for (JTextField textField : textFields) { reportPanel.add(textField); }

        reportDialog = new JDialog();
        reportDialog.setModalityType(JDialog.DEFAULT_MODALITY_TYPE);
        reportDialog.add(reportPanel);
        reportDialog.pack();
        reportDialog.setVisible(true);
    }
}
