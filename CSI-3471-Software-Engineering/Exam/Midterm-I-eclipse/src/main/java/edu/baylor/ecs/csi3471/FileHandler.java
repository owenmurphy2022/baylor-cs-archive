package edu.baylor.ecs.csi3471;

import javax.swing.*;
import javax.swing.filechooser.FileNameExtensionFilter;
import javax.swing.filechooser.FileSystemView;
import java.io.*;
import java.util.HashSet;
import java.util.List;

public class FileHandler extends JFrame {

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

    public enum FileTree {FOLDER, FILE}

    public static void exportNewFile(String fileName,
                                     FileHandler.FileExtension fileExtension) {
        // prompt user to choose folder to store file in
        String folder = (new FileHandler().getPath(FileTree.FOLDER, fileExtension));

        // create absolute file path name & add file extension name
        folder = folder.concat(fileName + FileHandler.determineFileExtension(fileExtension));

        try {
            File file = new File(folder);

            if (file.createNewFile()) {
                Table.logger.info("FileHandler created: " + file.getName());

                // populate the exported file
                populateExportFile(file, fileExtension);

            } else {
                Table.logger.info("FileHandler is already created");
            }
        } catch (IOException e) {
            Table.logger.warning("IOException raised");
            e.printStackTrace();
        }
    }

    public static void populateExportFile(File file, FileHandler.FileExtension fileExtension) {

        String fileExtensionStr = determineFileDelimiter(fileExtension);

        BufferedWriter writer = null;
        try {

            writer = new BufferedWriter(new FileWriter(file));
            String line = "";

            for (int i = 0; i < 4; i++) {
                line = line.concat(Table.colNames[i] + fileExtensionStr);
            }

            writer.write(line + "optional" + fileExtensionStr + "\n");

            for(Animal animal : Table.animalSet) {

                List<String> list = animal.produceFields();

                for (String value : list) {
                    writer.write(value + fileExtensionStr);
                }

                writer.write("\n");
            }

        } catch (IOException e) {
            Table.logger.warning("IOException raised");
            e.printStackTrace();
        } finally {
            if (writer != null) {
                try {
                    writer.close();
                } catch (IOException e) {
                    System.err.println(e.getLocalizedMessage());
                }
            }
        }
    }

    public static void populateTable(FileHandler.FileExtension fileExtension) {

        try {
            // we are passing in a file
            loadFile(new FileHandler().getPath(FileTree.FILE, fileExtension), fileExtension);
        } catch (IOException e) {
            e.printStackTrace();
            System.exit(1);
        }
    }

    public static void loadFile(String file, FileHandler.FileExtension fileExtension) throws FileNotFoundException {

        BufferedReader reader = null;
        String delimiter = FileHandler.determineFileDelimiter(fileExtension);

        // replace the current table if populated
        /*if (tableModel.getRowCount() > 0) {
            for (int i = tableModel.getRowCount() - 1; i >= 0; i--) {
                tableModel.removeRow(i);
            }
        }

        // add column headers if not already in
        if (!(tableModel.getColumnCount() > 0)) {
            for (String str : Table.colNames) {
                tableModel.addColumn(str);
            }
        }*/

        try {
            try {
                reader = new BufferedReader(new FileReader(new java.io.File(file)));

                String line = null;

                reader.readLine();  // throw away first line

                Table.animalSet = new HashSet<>(); // creating new set of Animals

                Table.logger.info("Loading file...");

                while ((line = reader.readLine()) != null) {

                    // get rid of spaces in the line only if it is .csv file
                    if (fileExtension != FileHandler.FileExtension.TSV) { line = line.replaceAll("\\s", ""); }

                    String[] split = line.split(delimiter); // split csv in each line
                    String lastVal = null;

                    if ((split[0].toUpperCase().equals("DOG")) || (split[0].toUpperCase().equals("CAT")) || (split[0].toUpperCase().equals("PIG"))) {
                        lastVal = split[4];
                    }

                    Table.addAnimal(new String[] {split[0], split[1], split[2], split[3], lastVal, lastVal, lastVal});
                    Table.addToTable(new String[] {split[0], split[1], split[2], split[3], " ", " ", " ", "Delete", "Edit"}, lastVal);

                }
            } catch (NullPointerException e) {
                System.out.println(e.getLocalizedMessage());
                System.err.println("FileHandler not found");
            }
        } catch (IOException e) {
            String hint = "";
            try {
                hint = "Current dir is: " + new java.io.File(".").getCanonicalPath();
            } catch (Exception local) {
                hint = local.getLocalizedMessage();
            }

            throw new FileNotFoundException(e.getLocalizedMessage() + "\n" + hint);

        } finally {
            if (reader != null) {
                try {
                    reader.close();
                } catch (IOException e) {
                    System.err.println(e.getLocalizedMessage());
                }
            }
        }

        Table.updateTotalNumberLines();
    }

    public static String determineFileExtension(FileHandler.FileExtension fileExtension) {
        String fileExtensionStr = "";

        switch (fileExtension) {
            case CSV:
            case SemiCSV:
                fileExtensionStr = ".csv";
                break;
            case TSV:
                fileExtensionStr =".tsv";
                break;
        }

        return fileExtensionStr;
    }

    public static String determineFileDelimiter(FileHandler.FileExtension fileExtension) {
        String fileDelimiter = "";

        switch (fileExtension) {
            case CSV:
                fileDelimiter = ",";
                break;
            case SemiCSV:
                fileDelimiter = ";";
                break;
            case TSV:
                fileDelimiter ="\t";
                break;
        }
        return fileDelimiter;
    }

    public String determineFileTree(FileTree fileTree, JFileChooser fc,
                                    FileHandler.FileExtension fileExtension) {

        String append = "";
        switch (fileTree) {
            case FILE:
                fc.setFileSelectionMode(JFileChooser.FILES_ONLY);
                fc.addChoosableFileFilter(
                        new FileNameExtensionFilter("file extension",
                                FileHandler.determineFileExtension(fileExtension)));
                break;
            case FOLDER:
                fc.setFileSelectionMode(JFileChooser.DIRECTORIES_ONLY);
                append = "/";
                break;
        }

        return append;
    }

    public String getPath(FileTree fileTree, FileHandler.FileExtension fileExtension) {

        String path = null;
        String append;
        JFileChooser fc = new JFileChooser(FileSystemView.getFileSystemView().getHomeDirectory());

        // determine if folder or file, append will have "/" otherwise none
        append = determineFileTree(fileTree, fc, fileExtension);

        int returnVal = fc.showOpenDialog(FileHandler.this);

        try {
            if (returnVal == JFileChooser.APPROVE_OPTION) {
                File file = fc.getSelectedFile();
                path = file.getAbsolutePath();
                path = path.concat(append);
            }

        } catch (NullPointerException e) {
            Table.logger.warning("NullPointerException raised");
            e.printStackTrace();
        }

        return path;
    }

}