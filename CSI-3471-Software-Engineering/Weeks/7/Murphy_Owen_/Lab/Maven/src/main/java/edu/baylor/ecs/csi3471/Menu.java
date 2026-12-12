package edu.baylor.ecs.csi3471;

import javax.swing.*;
import javax.swing.table.DefaultTableModel;
import javax.swing.table.TableModel;
import java.awt.event.ActionEvent;
import java.awt.event.ActionListener;

public class Menu {

    public static AbstractAction getEditDeleteButton(SetUpTable.TableButtons tb) {
        return new AbstractAction() {
            public void actionPerformed(ActionEvent e) {
                JTable table = (JTable)e.getSource();
                int modelRow = Integer.parseInt(e.getActionCommand());
                WindowCreator window = new WindowCreator();

                if (tb == SetUpTable.TableButtons.EDIT) {   // Edit Button
                    window.add_edit_window(table, modelRow, false);
                } else if (tb == SetUpTable.TableButtons.DELETE) { // delete button
                    window.deleteConfirmWindow(table, modelRow);
                }
            }
        };
    }

    public static JMenuItem addButton(final DefaultTableModel tableModel, final JTable table) {
        JMenuItem addItem = new JMenuItem("Add Item");
        boolean addRow = true;

        addItem.addActionListener(new ActionListener() {
            @Override
            public void actionPerformed(ActionEvent e) {
                WindowCreator window = new WindowCreator();
                tableModel.addRow(new String[]{" ", " ", " ", " ", " ", " ", " ", "Delete", "Edit"});
                int rowSum = table.getRowCount();
                window.add_edit_window(table, rowSum - 1, addRow);
            }
        });

        return addItem;
    }

    public static JMenuItem importButton(final DefaultTableModel tableModel) {
        JMenuItem importFile = new JMenuItem("Import File");

        importFile.addActionListener(new ActionListener() {
            @Override
            public void actionPerformed(ActionEvent e) {
                WindowCreator window = new WindowCreator();
                window.importExportWindow(tableModel, WindowCreator.Directive.IMPORT);
            }
        });

        return importFile;
    }

    public static JMenuItem exportButton(final DefaultTableModel tableModel) {
        JMenuItem exportFile = new JMenuItem("Export File");

        exportFile.addActionListener(new ActionListener() {
            @Override
            public void actionPerformed(ActionEvent e) {
                WindowCreator window = new WindowCreator();
                window.importExportWindow(tableModel, WindowCreator.Directive.EXPORT);
            }
        });

        return exportFile;
    }

    public static void customizeMenu(final DefaultTableModel tableModel, final JTable table, JMenuBar menuBar) {
        JMenu menu = new JMenu("Menu");
        menu.getAccessibleContext().setAccessibleDescription("Basic");
        menuBar.add(menu);

        // create "Add" Button
        menu.add(addButton(tableModel, table));

        // create "Import" Button
        menu.add(importButton(tableModel));

        // create "Export" button
        menu.add(exportButton(tableModel));
    }
}
