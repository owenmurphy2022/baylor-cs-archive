package edu.baylor.ecs.csi3471.menuBar;

import edu.baylor.ecs.csi3471.thread.CountThread;
import edu.baylor.ecs.csi3471.thread.DebtThread;
import edu.baylor.ecs.csi3471.thread.EarningsThread;
import edu.baylor.ecs.csi3471.ui.Table;
import edu.baylor.ecs.csi3471.ui.Window;
import edu.baylor.ecs.csi3471.file.FileHandler;

import javax.swing.*;
import javax.swing.table.DefaultTableModel;
import java.awt.event.ActionEvent;
import java.awt.event.ActionListener;
import java.util.Arrays;
public class ButtonListener {

    public static ActionListener addReportListener(JComboBox<String> box) {
        return e -> {
            String state = (String)box.getSelectedItem();
            System.out.println(box.getMaximumRowCount());
            CountThread countThread = new CountThread((state));
            DebtThread debtThread = new DebtThread(state);
            EarningsThread earningsThread = new EarningsThread(state);

            countThread.start();
            debtThread.start();
            earningsThread.start();

        };
    }

    public static AbstractAction getDeleteButton() {
        return new AbstractAction() {
            @Override
            public void actionPerformed(ActionEvent e) {
                int modelRow = Integer.parseInt(e.getActionCommand());
                Table.logger.info("Delete button clicked");

                // if user wants to delete, then delete
                if (Window.deleteConfirmWindow() == JOptionPane.YES_OPTION) {
                    Table.logger.info("User has agreed to delete row " + modelRow);
                    ((DefaultTableModel) Table.table.getModel()).removeRow(modelRow);

                    int id = (int)Table.table.getModel().getValueAt(modelRow, 0);

                    boolean done = false;
                    for (int i = 0; i < Table.universities.size() && !done; i++) {

                        if (Table.universities.get(i).getId() == id) {
                            Table.universities.remove(i);
                            done = true;
                        }
                    }
                }
                Table.updateTotalNumberLines();
            }
        };
    }

    public static ActionListener getReportButton() {
        return e -> {
            Table.logger.info("Report button clicked");
            Window.reportDialog();
        };
    }

    public static ActionListener getExportButton() {
        return e -> {
            Table.logger.info("Export button clicked");
            String fileName = Window.inputFileNameWindow();
            if ((fileName != null && !fileName.equals(""))) { FileHandler.exportNewFile(fileName); };
        };
    }

    public static ActionListener getImportButton() {
        return e -> {
            Table.logger.info("User wants to import a file to the table");
            FileHandler.populateTable();
            Table.logger.info("Table initialized");
            Report.initializeStateComboBox();
        };
    }

    public static AbstractAction getEditButton() {
        return new AbstractAction() {
            @Override
            public void actionPerformed(ActionEvent e) {
                Table.logger.info("User wants to edit a university");

                Table.editCurrentRow = Integer.parseInt(e.getActionCommand());

                System.out.println("edit row: " + Table.editCurrentRow);

                Window.add_edit_window(Table.TableButtons.EDIT);
            }
        };
    }

    public static ActionListener getSaveButton (JTextField []textFields, JFrame frame, Table.TableButtons tableButtons) {
        return e -> {
            frame.dispose();

            Arrays.stream(textFields).forEach(x -> x.setText((x.getText().equals("")) ? " ": x.getText()));

            String []str = new String[textFields.length + 2];

            for (int i = 0; i < textFields.length; i++) { str[i] = textFields[i].getText(); }

            str[textFields.length] = "Delete";
            str[textFields.length + 1] = "Edit";

            if (tableButtons == Table.TableButtons.ADD) { Table.addToTable(str); }
            else if (tableButtons == Table.TableButtons.EDIT) {

                DefaultTableModel tableModel = (DefaultTableModel) Table.table.getModel();
                for (int i = 0; i < textFields.length; i++) { tableModel.setValueAt(textFields[i].getText(), Table.editCurrentRow, i); }
            }
            Table.addUniversity(str);

            Table.updateTotalNumberLines();
        };
    }

    public static ActionListener getCancelButton (JFrame frame) {
        return e ->  {
            frame.dispose();
            Table.logger.info("Cancel Button pressed");
        };
    }

    public static ActionListener getAddButton() {
        return e -> {
            Table.logger.info("User wants to add another university");
            Window.add_edit_window(Table.TableButtons.ADD);
        };
    }
}
