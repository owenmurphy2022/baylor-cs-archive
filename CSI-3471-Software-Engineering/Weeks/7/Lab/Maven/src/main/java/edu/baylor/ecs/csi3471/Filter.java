package edu.baylor.ecs.csi3471;

import javax.swing.*;
import javax.swing.event.DocumentEvent;
import javax.swing.event.DocumentListener;
import javax.swing.table.TableModel;
import javax.swing.table.TableRowSorter;
import java.util.Arrays;

public class Filter {

    static int columnWidth = 5;         // represents the width of each filter text box
    static JTextField[] textFields = null;
    static int numFilter = 4;

    public static void updateFilter(final JTextField f, final int i, final TableRowSorter<TableModel> sorter) {
        f.getDocument().addDocumentListener(new DocumentListener() {
            @Override
            public void insertUpdate(DocumentEvent e) {
                search(f.getText());
            }

            @Override
            public void removeUpdate(DocumentEvent e) {
                search(f.getText());
            }

            @Override
            public void changedUpdate(DocumentEvent e) {
                search(f.getText());
            }
            public void search(String str) {
                if (str.length() == 0) {
                    sorter.setRowFilter(null);
                    Table.setNumberFilterLinesToZero();

                } else {
                    RowFilter rf = RowFilter.regexFilter(str, i);
                    sorter.setRowFilter(rf);
                    Table.updateNumberFilteredLines();
                }
            }
        });
    }

    public static void populateFilter(int n, JPanel panel, TableRowSorter<TableModel> sorter) {
        textFields = new JTextField[n];

        for (int i = 0; i < n; i++) {
            JTextField textField = new JTextField();
            textField.setColumns(columnWidth);
            textFields[i] = textField;
            panel.add(textFields[i]);
            Filter.updateFilter(textFields[i], i, sorter);
        }
    }
}
