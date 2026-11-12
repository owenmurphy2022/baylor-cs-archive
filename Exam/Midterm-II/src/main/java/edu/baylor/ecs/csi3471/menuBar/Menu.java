package edu.baylor.ecs.csi3471.menuBar;

import javax.swing.*;

public class Menu {

    public static JMenuItem addButton() {
        JMenuItem addItem = new JMenuItem("Add Item");

        addItem.addActionListener(ButtonListener.getAddButton());

        return addItem;
    }

    public static JMenuItem importButton() {
        JMenuItem importFile = new JMenuItem("Import");

        importFile.addActionListener(ButtonListener.getImportButton());

        return importFile;
    }

    public static JMenuItem exportButton() {
        JMenuItem exportFile = new JMenuItem("Export");

        exportFile.addActionListener(ButtonListener.getExportButton());

        return exportFile;
    }

    public static void customizeMenu(JMenuBar menuBar) {
        JMenu menu = new JMenu("Menu");
        menu.getAccessibleContext().setAccessibleDescription("Basic");
        menuBar.add(menu);

        // create "Add" Button
        menu.add(addButton());

        // create "Import" Button
        menu.add(importButton());

        // create "Export" button
        menu.add(exportButton());
    }
}
