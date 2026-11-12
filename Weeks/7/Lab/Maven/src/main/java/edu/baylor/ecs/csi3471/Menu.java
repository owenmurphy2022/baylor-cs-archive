package edu.baylor.ecs.csi3471;

import javax.swing.*;

public class Menu {

    public enum Directive {IMPORT, EXPORT}

    public static JMenuItem addButton() {
        JMenuItem addItem = new JMenuItem("Add Item");

        addItem.addActionListener(ButtonAction.getAddButton());

        return addItem;
    }

    public static JMenuItem importButton() {
        JMenuItem importFile = new JMenuItem("Import");

        importFile.addActionListener(ButtonAction.getImportButton());

        return importFile;
    }

    public static JMenuItem exportButton() {
        JMenuItem exportFile = new JMenuItem("Export");

        exportFile.addActionListener(ButtonAction.getExportButton());

        return exportFile;
    }

    public static JMenuItem reportButton() {
        JMenuItem generateReport = new JMenuItem("Report");

        generateReport.addActionListener(ButtonAction.getReportButton());

        return generateReport;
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

        // create "Report" button
        menu.add(reportButton());
    }
}
