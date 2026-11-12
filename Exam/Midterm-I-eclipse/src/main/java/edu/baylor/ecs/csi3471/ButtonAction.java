package edu.baylor.ecs.csi3471;


import sun.tools.jconsole.Tab;

import javax.annotation.processing.FilerException;
import javax.swing.*;
import javax.swing.table.DefaultTableModel;
import java.awt.event.ActionEvent;
import java.awt.event.ActionListener;

public class ButtonAction {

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
                }
                Table.updateTotalNumberLines();
            }
        };
    }

    static ActionListener getImportButton() {
        return new ActionListener() {
            @Override
            public void actionPerformed(ActionEvent e) {
                Table.logger.info("Import button clicked");
                Window.importExportWindow(Menu.Directive.IMPORT);
            }
        };
    }

    static ActionListener getExportButton() {
        return new ActionListener() {
            @Override
            public void actionPerformed(ActionEvent e) {
                Table.logger.info("Export button clicked");
                Window.importExportWindow(Menu.Directive.EXPORT);
            }
        };
    }

    public static AbstractAction getEditButton() {
        return new AbstractAction() {
            @Override
            public void actionPerformed(ActionEvent e) {
                Table.logger.info("Edit button clicked");

                Window.add_edit_window(Table.TableButtons.EDIT);
            }
        };
    }

    public static ActionListener getSaveButton (JTextField []textFields, JFrame frame) {
        return new ActionListener() {
            @Override
            public void actionPerformed(ActionEvent e) {
                frame.dispose();

                ((DefaultTableModel)Table.table.getModel()).addRow(new String[]{
                        textFields[0].getText(), textFields[1].getText(),
                        textFields[2].getText(), textFields[3].getText(),
                        textFields[4].getText(), textFields[5].getText(),
                        textFields[6].getText(), "Delete", "Edit"});

                Table.addAnimal(new String[] {textFields[0].getText(), textFields[1].getText(),textFields[2].getText(),
                        textFields[3].getText(), textFields[4].getText(), textFields[5].getText(), textFields[6].getText()});

                Table.updateTotalNumberLines();
            }
        };
    }

    public static ActionListener getCancelButton (JFrame frame) {
        return new ActionListener() {
            @Override
            public void actionPerformed(ActionEvent e) {
                frame.dispose();
            }
        };
    }



    public static ActionListener getAddButton() {
        return new ActionListener() {
            public void actionPerformed(ActionEvent e) {
                Table.logger.info("Add button clicked");
                Window.add_edit_window(Table.TableButtons.ADD);
            }
        };
    }

    public static ActionListener getFileTypeButton(FileHandler.FileExtension fileExtension, Menu.Directive directive) {
        return new ActionListener() {
            @Override
            public void actionPerformed(ActionEvent e) {

                JOptionPane.getRootFrame().dispose();

                if (directive == Menu.Directive.EXPORT) {
                    Table.logger.info("export button clicked");
                    FileHandler.exportNewFile(Window.inputFileNameWindow(), fileExtension);
                } else {
                    FileHandler.populateTable(fileExtension);
                }
            }
        };
    }

}
