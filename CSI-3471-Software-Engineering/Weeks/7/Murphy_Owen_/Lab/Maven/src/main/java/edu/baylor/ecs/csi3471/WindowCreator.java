package edu.baylor.ecs.csi3471;

import javax.swing.*;
import javax.swing.table.DefaultTableModel;
import java.awt.*;
import java.awt.event.ActionEvent;
import java.awt.event.ActionListener;
import java.util.Arrays;
import java.util.Set;

public class WindowCreator extends JDialog implements ActionListener {

    public enum Directive {IMPORT, EXPORT}

    // This enum specifies the file type and the next allows for '++' functionality
    // used inside a for loop oo avoid long switch
    public enum FileExtension {
        CSV, TSV, SemiCSV {

            @Override
            public FileExtension next() {
                return values()[0];
            }
        };
        public FileExtension next() {
            return values()[ordinal() + 1];
        }
    }

    public void inputFileNameWindow(FileExtension fileType) {
        String file = JOptionPane.showInputDialog("Enter file name:");
        ChooseFile.exportNewFile(file, fileType);
    }

    void deleteConfirmWindow(JTable table, int modelRow) {

        int result = JOptionPane.showConfirmDialog(null,"Click to confirm", "Confirmation",
                JOptionPane.YES_NO_OPTION, JOptionPane.QUESTION_MESSAGE);
        if (result == JOptionPane.YES_OPTION) {
            ((DefaultTableModel) table.getModel()).removeRow(modelRow);
        }
    }

    void importExportWindow(final DefaultTableModel tableModel, Directive directive) {

        // create buttons
        JButton[] buttons = {new JButton("CSV"), new JButton("TSV"), new JButton("SCSV")};
        Object[] options = new Object[buttons.length];

        // Adding to options buttons, options will be displayed in OptionsDialog
        System.arraycopy(buttons, 0, options, 0, options.length);

        // add actionListener to buttons
        FileExtension fileExtension = FileExtension.SemiCSV;    // serves to know file extension on
        for (int i = 0; i < options.length; i++) {
            fileExtension = fileExtension.next();   // get next file extension

            FileExtension finalFileExtension = fileExtension;   // final file extension
            buttons[i].addActionListener(e -> {

                JOptionPane.getRootFrame().dispose();   // close dialog

                // add action to export
                if (directive == Directive.EXPORT) {
                    WindowCreator window = new WindowCreator();
                    window.inputFileNameWindow(finalFileExtension);
                }

                // add action to import
                else if (directive == Directive.IMPORT) {
                    ChooseFile.populateTable(tableModel, finalFileExtension);
                }
            });
        }

        // show option dialog
        JOptionPane.showOptionDialog(null, "Choose One", "File Type",
                JOptionPane.DEFAULT_OPTION, JOptionPane.QUESTION_MESSAGE, null, options,
                null);
    }

    void add_edit_window(final JTable table, final int model, final boolean addRow) {

        final int numEditableColumns = 7;
        String[] labels = { "Animal: ", "ID: ", "Name: ", "Age: ", "Weight: ", "Breed: ",
                            "Color: "};

        // setting frame and the panels with grid layout
        final JFrame frame = new JFrame("Edit");
        JPanel inputGridPanel = new JPanel(new GridLayout(7, 2));
        JPanel buttonGridPanel = new JPanel(new GridLayout(1, 1));

        // getting labels and text fields ready

        JLabel[] columnLabels = new JLabel[numEditableColumns];
        final JTextField[] colTextFields = new JTextField[numEditableColumns];

        // adding the text field in the
        for (int i = 0; i < numEditableColumns; i++) {
            columnLabels[i] = new JLabel(labels[i], JLabel.CENTER);
            inputGridPanel.add(columnLabels[i], BorderLayout.CENTER);
            colTextFields[i] = new JTextField(table.getValueAt(model, i).toString());
            inputGridPanel.add(colTextFields[i]);
        }

        JButton [] buttons = {new JButton("Save"), new JButton("Cancel")};


        for (int i = 0; i < buttons.length; i++) {
            int finalI = i;
            buttons[i].addActionListener(e -> {
                frame.dispose();

                int value = 0;
                // Save button Action
                if (finalI == 0) {
                    String animal = (colTextFields[0].getText()).replaceAll("\\s", "");
                    for (int k = 0; k < numEditableColumns; k++) {
                        table.setValueAt(colTextFields[k].getText(), model, k);
                    }

                    switch (animal.toUpperCase()) {
                        case "DOG":
                            SetUpTable.animalSet.add(new Dog(colTextFields[0].getText(),
                                    Integer.parseInt(colTextFields[1].getText()), colTextFields[2].getText(),
                                    Integer.parseInt(colTextFields[3].getText()), colTextFields[5].getText()));
                            break;
                        case "CAT":
                            SetUpTable.animalSet.add(new Cat(colTextFields[0].getText(),
                                    Integer.parseInt(colTextFields[1].getText()), colTextFields[2].getText(),
                                    Integer.parseInt(colTextFields[3].getText()), colTextFields[6].getText()));
                            break;
                        case "PIG":
                            SetUpTable.animalSet.add(new Pig(colTextFields[0].getText(),
                                    Integer.parseInt(colTextFields[1].getText()), colTextFields[2].getText(),
                                    Integer.parseInt(colTextFields[3].getText()), Double.parseDouble(colTextFields[4].getText())));
                            break;
                        default:
                            SetUpTable.animalSet.add(new Animal(colTextFields[0].getText(),
                                    Integer.parseInt(colTextFields[1].getText()), colTextFields[2].getText(),
                                    Integer.parseInt(colTextFields[3].getText())));
                            break;
                    }

                } else { // Cancel Button action
                    if(addRow) {
                        ((DefaultTableModel) table.getModel()).removeRow(model);
                    }
                }
            });
        }

        Arrays.stream(buttons).forEach(buttonGridPanel::add);

        frame.add(inputGridPanel, BorderLayout.CENTER);
        frame.add(buttonGridPanel, BorderLayout.SOUTH);
        frame.setSize(300, 300);
        frame.setLocationRelativeTo(null);
        frame.getRootPane().setDefaultButton(buttons[0]);   // default button is save
        frame.setVisible(true);
    }

    @Override
    public void actionPerformed(ActionEvent e) { dispose(); }

}
