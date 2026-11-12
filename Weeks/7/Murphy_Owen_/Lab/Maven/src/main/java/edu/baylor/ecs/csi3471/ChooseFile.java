package edu.baylor.ecs.csi3471;

import javax.swing.*;
import javax.swing.filechooser.FileNameExtensionFilter;
import javax.swing.filechooser.FileSystemView;
import javax.swing.table.DefaultTableModel;
import java.io.*;
import java.util.HashSet;

public class ChooseFile extends JFrame {

    public static String[] colNames = {"Animal", "ID", "Name", "Age", "Weight", "Breed",
            "Color", "Delete", "Edit"};
    public enum FileTree {FOLDER, FILE}

    public String getPath(FileTree fileTree, WindowCreator.FileExtension fileExtension) {

        String path = null;
        String append;
        JFileChooser fc = new JFileChooser(FileSystemView.getFileSystemView().getHomeDirectory());

        // determine if folder or file, append will have "/" otherwise none
        append = determineFileTree(fileTree, fc, fileExtension);

        int returnVal = fc.showOpenDialog(ChooseFile.this);

        try {
            if (returnVal == JFileChooser.APPROVE_OPTION) {
                File file = fc.getSelectedFile();
                path = file.getAbsolutePath();
                path = path.concat(append);
            }

        } catch (NullPointerException e) {
            System.out.println(e.getMessage());
            System.exit(1);
        }

        return path;
    }

    public String determineFileTree(FileTree fileTree, JFileChooser fc,
                                  WindowCreator.FileExtension fileExtension) {

        String append = "";
        switch (fileTree) {
            case FILE:
                fc.setFileSelectionMode(JFileChooser.FILES_ONLY);
                fc.addChoosableFileFilter(
                        new FileNameExtensionFilter("file extension",
                                ChooseFile.determineFileExtension(fileExtension)));
                break;
            case FOLDER:
                fc.setFileSelectionMode(JFileChooser.DIRECTORIES_ONLY);
                append = "/";
                break;
        }

        return append;
    }


    public static void exportNewFile(String fileName,
                                     WindowCreator.FileExtension fileExtension) {
        // prompt user to choose folder to store file in
        String folder = (new ChooseFile().getPath(FileTree.FOLDER, fileExtension));

        // create absolute file path name & add file extension name
        folder = folder.concat(fileName + ChooseFile.determineFileExtension(fileExtension));

        try {
            File file = new File(folder);

            if (file.createNewFile()) {
                System.out.println("File created: " + file.getName());

                // populate the exported file
                populateExportFile(file, fileExtension);

            } else {
                System.out.println("File is already created");
            }
        } catch (IOException e) {
            System.out.println("Error");
            e.printStackTrace();
        }
    }

    public static void populateExportFile(File file, WindowCreator.FileExtension fileExtension) {

        String fileExtensionStr = determineFileDelimiter(fileExtension);

        BufferedWriter writer = null;
        try {

            writer = new BufferedWriter(new FileWriter(file));
            String line = "";

            for (int i = 0; i < 4; i++) {
                line = line.concat(colNames[i] + fileExtensionStr);
            }

            writer.write(line + "optional" + fileExtensionStr + "\n");

            for(Animal animal : SetUpTable.animalSet) {
                writer.write(
                        animal.getAnimal() + fileExtensionStr
                        + animal.getId() + fileExtensionStr
                        + animal.getName() + fileExtensionStr
                        + animal.getAge() + fileExtensionStr
                );

                // checking if a subtype of Animal
                if (animal instanceof Pig) {    // convert to Pig -> get weight -> toString -> write
                    writer.write(Double.toString(((Pig) animal).getWeight()));
                } else if (animal instanceof Cat){  // convert to Cat -> get Color -> write
                    writer.write(((Cat) animal).getColor());
                } else if (animal instanceof  Dog) {    // convert to Dog -> get Breed -> write
                    writer.write(((Dog) animal).getBreed());
                }
                writer.write(fileExtensionStr + "\n");
            }

        } catch (IOException e) {
            e.printStackTrace();
            System.out.println("Error");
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

    public static void populateTable(DefaultTableModel tableModel, WindowCreator.FileExtension fileExtension) {

        try {
            // we are passing in a file
            loadFile(callGetPath(FileTree.FILE, fileExtension), tableModel, fileExtension);
        } catch (IOException e) {
            e.printStackTrace();
            System.exit(1);
        }
    }

    public static String callGetPath(FileTree fileTree, WindowCreator.FileExtension fileExtension) {
        return (new ChooseFile().getPath(fileTree, fileExtension));
    }

    public static void loadFile(String file, DefaultTableModel tableModel, WindowCreator.FileExtension fileExtension) throws FileNotFoundException {

        BufferedReader reader = null;
        String delimiter = ChooseFile.determineFileDelimiter(fileExtension);

        // replace the current table if populated
        if (tableModel.getRowCount() > 0) {
            for (int i = tableModel.getRowCount() - 1; i >= 0; i--) {
                tableModel.removeRow(i);
            }
        }

        // add column headers if not already in
        if (!(tableModel.getColumnCount() > 0)) {
            for (String str : colNames) {
                tableModel.addColumn(str);
            }
        }

        try {
            try {
                reader = new BufferedReader(new FileReader(new File(file)));

                String line = null;

                reader.readLine();  // throw away first line

                SetUpTable.animalSet = new HashSet<>(); // creating new set of Animals

                System.out.println("Loading file...");

                while ((line = reader.readLine()) != null) {

                    // get rid of spaces in the line only if it is .csv file
                    if (fileExtension != WindowCreator.FileExtension.TSV) { line = line.replaceAll("\\s", ""); }

                    String[] split = line.split(delimiter); // split csv in each line

                    // all rows will have this form
                    String[] vector = {split[0], split[1], split[2], split[3], " ", " ", " ", "Delete", "Edit"};

                    // check for special cases
                    switch (vector[0].toUpperCase()) {
                        case "PIG":
                            vector[4] = split[4];
                            SetUpTable.animalSet.add(new Pig(split[0], Integer.parseInt(split[1]), split[2], Integer.parseInt(split[3]), Double.parseDouble(split[4])));
                            break;
                        case "DOG":
                            vector[5] = split[4];
                            SetUpTable.animalSet.add(new Dog(split[0], Integer.parseInt(split[1]), split[2], Integer.parseInt(split[3]), split[4]));
                            break;
                        case "CAT":
                            vector[6] = split[4];
                            SetUpTable.animalSet.add(new Dog(split[0], Integer.parseInt(split[1]), split[2], Integer.parseInt(split[3]), split[4]));
                            break;
                        default:
                            SetUpTable.animalSet.add(new Animal(split[0], Integer.parseInt(split[1]), split[2], Integer.parseInt(split[3])));
                            break;
                    }
                    tableModel.addRow(vector);
                }
            } catch (NullPointerException e) {
                System.out.println(e.getLocalizedMessage());
                System.err.println("File now found");

            }



        } catch (IOException e) {
            String hint = "";
            try {
                hint = "Current dir is: " + new File(".").getCanonicalPath();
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
    }

    public static String determineFileExtension(WindowCreator.FileExtension fileExtension) {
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

    public static String determineFileDelimiter(WindowCreator.FileExtension fileExtension) {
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
}