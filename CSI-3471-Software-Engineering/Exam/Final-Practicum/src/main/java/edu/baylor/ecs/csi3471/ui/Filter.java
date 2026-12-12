package edu.baylor.ecs.csi3471.ui;

import javax.swing.*;
import javax.swing.event.DocumentEvent;
import javax.swing.event.DocumentListener;
import javax.swing.table.TableModel;
import javax.swing.table.TableRowSorter;
import java.awt.*;

public class Filter {

    static JTextField[] textFields = null;

    static String[] filterNames = {"Id", "Name", "City", "Abbrev", "URL",
            "MD Earn", "Grad Debt"};

    public static void updateFilter(final JTextField f, final int i, final TableRowSorter<TableModel> sorter) {
        f.getDocument().addDocumentListener(new DocumentListener() {
            @Override
            public void insertUpdate(DocumentEvent e) { search(f.getText()); }

            @Override
            public void removeUpdate(DocumentEvent e) { search(f.getText()); }

            @Override
            public void changedUpdate(DocumentEvent e) { search(f.getText()); }

            public void search(String str) {
                if (str.length() == 0) {
                    sorter.setRowFilter(null);
                    Table.updateNumberFilteredLines();
                } else {
                    RowFilter rf = RowFilter.regexFilter(str, i);
                    sorter.setRowFilter(rf);
                    Table.updateNumberFilteredLines();
                }
            }
        });
    }

    public static void populateFilter(JPanel panel, TableRowSorter<TableModel> sorter) {

        textFields = new JTextField[filterNames.length];

        for (int i = 0; i < textFields.length; i++) {
            textFields[i] = new JTextField();
            panel.add(textFields[i]);
            Filter.updateFilter(textFields[i], i, sorter);
        }
    }

    public static JPanel getFilterPanel(TableRowSorter<TableModel> sorter) {
        JPanel filterPanel = new JPanel();
        filterPanel.setLayout(new BoxLayout(filterPanel, BoxLayout.Y_AXIS));

        filterPanel.add(getFilterNamesPanel());
        filterPanel.add(getFilterTextFieldsPanel(sorter));

        return filterPanel;
    }

    public static JPanel getFilterTextFieldsPanel(TableRowSorter<TableModel> sorter) {
        JPanel filterTextFieldsPanel = new JPanel();
        filterTextFieldsPanel.setLayout(new BoxLayout(filterTextFieldsPanel, BoxLayout.X_AXIS));

        populateFilter(filterTextFieldsPanel, sorter);

        return filterTextFieldsPanel;
    }

    public static JPanel getFilterNamesPanel() {
        JPanel filterNamePanel = new JPanel();

        filterNamePanel.setLayout(new GridLayout(1, filterNames.length));

        for (String filterName : filterNames) { filterNamePanel.add(new JLabel(filterName, JLabel.CENTER)); }

        return filterNamePanel;
    }
}
