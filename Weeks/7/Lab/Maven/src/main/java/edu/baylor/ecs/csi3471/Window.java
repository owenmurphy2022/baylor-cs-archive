package edu.baylor.ecs.csi3471;


import javax.swing.*;
import javax.swing.table.DefaultTableModel;
import javax.swing.table.TableModel;
import javax.swing.table.TableRowSorter;
import java.awt.*;

public class Window {



    public static void mainWindow() {
        JFrame frame = new JFrame("Table");
        frame.setDefaultCloseOperation(JFrame.EXIT_ON_CLOSE);
        frame.setSize(new Dimension(1200, 700));

        // Create the scroll pane and add the table to it.
        JScrollPane scrollPane = new JScrollPane(Table.createUI());

        // Add the scroll pane to this panel.
        frame.getContentPane().add(scrollPane);

        // create & add menu bar and "Add Item" button to frame
        JMenuBar menuBar = new JMenuBar();
        Menu.customizeMenu(menuBar);

        frame.setJMenuBar(menuBar);

        JPanel filterPanel = new JPanel(new FlowLayout(FlowLayout.LEADING));

        // create the table row sorter
        TableRowSorter<TableModel> sorter = new TableRowSorter<TableModel>(Table.table.getModel());
        Table.table.setRowSorter(sorter);

        Filter.populateFilter(Filter.numFilter, filterPanel, sorter);

        frame.add(filterPanel, BorderLayout.NORTH);

        JPanel bottomPanel = new JPanel();
        bottomPanel.setLayout(new BoxLayout(bottomPanel, BoxLayout.Y_AXIS));
        JPanel numLinesPanel = new JPanel(new GridLayout(2, 2));

        JLabel numLinesLabel = new JLabel(Table.totalLinesLabel);
        Table.numLinesLabelCalculate = new JLabel("0");
        JLabel numFilterLinesLabel = new JLabel(Table.filterLinesLabel);
        Table.numFilteredLines = new JLabel("0");



        numLinesPanel.add(numLinesLabel);
        numLinesPanel.add(Table.numLinesLabelCalculate);
        numLinesPanel.add(numFilterLinesLabel);
        numLinesPanel.add(Table.numFilteredLines);

        bottomPanel.add(ComboBox.getComboBoxPanel());
        bottomPanel.add(numLinesPanel);


        frame.add(bottomPanel, BorderLayout.SOUTH);




        frame.setVisible(true);
    }


    public static String inputFileNameWindow() {
        return JOptionPane.showInputDialog("Enter file name:");
    }

    public static int deleteConfirmWindow() {
        return JOptionPane.showConfirmDialog(null,"Click to confirm", "Confirmation",
                JOptionPane.YES_NO_OPTION, JOptionPane.QUESTION_MESSAGE);
    }

    public static void importExportWindow(Menu.Directive directive) {

        // create buttons
        JButton[] buttons = {new JButton("CSV"), new JButton("TSV"), new JButton("SCSV")};
        Object[] options = new Object[buttons.length];

        // Adding to options buttons, options will be displayed in OptionsDialog
        System.arraycopy(buttons, 0, options, 0, options.length);

        buttons[0].addActionListener(ButtonAction.getFileTypeButton(FileHandler.FileExtension.CSV, directive));
        buttons[1].addActionListener(ButtonAction.getFileTypeButton(FileHandler.FileExtension.TSV, directive));
        buttons[2].addActionListener(ButtonAction.getFileTypeButton(FileHandler.FileExtension.SemiCSV, directive));

        // show option dialog
        JOptionPane.showOptionDialog(null, "Choose One", "FileHandler Type",
                JOptionPane.DEFAULT_OPTION, JOptionPane.QUESTION_MESSAGE, null, options,
                null);
    }

    static void add_edit_window(Table.TableButtons tableButtons) {

        String[] labels = { "Animal: ", "ID: ", "Name: ", "Age: ", "Weight: ", "Breed: ",
                            "Color: "};

        // setting frame and the panels with grid layout
        final JFrame frame = new JFrame("Edit");
        JPanel inputGridPanel = new JPanel(new GridLayout(7, 2));
        JPanel buttonGridPanel = new JPanel(new GridLayout(1, 1));

        // getting labels and text fields ready
        JLabel[] columnLabels = new JLabel[Table.numEditableColumns];
        final JTextField[] colTextFields = new JTextField[Table.numEditableColumns];

        // adding the text field in the
        for (int i = 0; i < Table.numEditableColumns; i++) {
            columnLabels[i] = new JLabel(labels[i], JLabel.CENTER);
            inputGridPanel.add(columnLabels[i], BorderLayout.CENTER);
            if (tableButtons == Table.TableButtons.ADD) {
                colTextFields[i] = new JTextField(" ");
            } else {
                colTextFields[i] = new JTextField(Table.table.getValueAt(Table.table.getRowCount() - 1, i).toString());
            }
            inputGridPanel.add(colTextFields[i]);
        }

        JButton saveButton = new JButton("Save");
        JButton cancelButton = new JButton("Cancel");

        saveButton.addActionListener(ButtonAction.getSaveButton(colTextFields, frame));
        cancelButton.addActionListener(ButtonAction.getCancelButton(frame));

        buttonGridPanel.add(saveButton);
        buttonGridPanel.add(cancelButton);
        frame.add(inputGridPanel, BorderLayout.CENTER);
        frame.add(buttonGridPanel, BorderLayout.SOUTH);
        frame.setSize(300, 300);
        frame.setLocationRelativeTo(null);
        frame.getRootPane().setDefaultButton(saveButton);   // default button is save
        frame.setVisible(true);
    }
}
