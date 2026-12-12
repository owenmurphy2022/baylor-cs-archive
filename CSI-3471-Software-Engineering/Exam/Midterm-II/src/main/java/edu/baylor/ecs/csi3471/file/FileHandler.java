package edu.baylor.ecs.csi3471.file;

import edu.baylor.ecs.csi3471.ui.Table;
import edu.baylor.ecs.csi3471.universities.University;

import javax.swing.*;
import javax.swing.filechooser.FileNameExtensionFilter;
import javax.swing.filechooser.FileSystemView;
import java.io.*;
import java.util.ArrayList;

public class FileHandler extends JFrame {

    public enum FileTree { FOLDER, FILE }

    public static void exportNewFile(String fileName) {
        // prompt user to choose folder to store file in
        String folder = (new FileHandler().getPath(FileTree.FOLDER));

        // create absolute file path name & add file extension name
        folder = folder.concat(fileName + ".csv");

        try {
            File file = new File(folder);

            if (file.createNewFile()) {
                Table.logger.info("FileHandler created: " + file.getName());

                // populate the exported file
                populateExportFile(file);

            } else { Table.logger.info("FileHandler is already created"); }
        } catch (IOException e) {
            Table.logger.warning("IOException raised");
            e.printStackTrace();
        }
    }

    public static void populateExportFile(File file) {
        BufferedWriter writer = null;

        try {
            writer = new BufferedWriter(new FileWriter(file));
            String line = "";

            for (int i = 0; i < Table.colNames.length; i++) { line = line.concat(Table.colNames[i] + ","); }

            line = line.substring(0, line.length() - 1);

            writer.write(line + "\n");

            for(University university : Table.universities) {

                writer.write(university.getId() + "," +
                        university.getName() + "," +
                        university.getCity() +  "," +
                        university.getAbbr() +  "," +
                        university.getUrl() + "," +
                        university.getMd_earn() + "," +
                        university.getGrad_debt());

                writer.write("\n");
            }

        } catch (IOException e) {
            Table.logger.warning("IOException raised");
            e.printStackTrace();
        } finally {
            if (writer != null) {
                try { writer.close(); }
                catch (IOException e) { System.err.println(e.getLocalizedMessage()); }
            }
        }
    }

    public static void populateTable() {

        // we are passing in a file
        try { loadFile(new FileHandler().getPath(FileTree.FILE)); }
        catch (IOException e) {
            Table.logger.warning("IOException raised");
            e.printStackTrace();
            System.exit(1);
        }
    }

    public static void loadFile(String file) throws FileNotFoundException {

        BufferedReader reader = null;
        String delimiter = ",";

        try {
            try {
                reader = new BufferedReader(new FileReader(new java.io.File(file)));

                String line = null;

                reader.readLine();  // throw away first line

                Table.universities = new ArrayList<>(); // creating new list of universities

                Table.logger.info("Loading file...");

                while ((line = reader.readLine()) != null) {

                    String[] split = line.split(delimiter); // split csv in each line
                    String []args = new String[split.length + 2];
                    int pos = args.length;

                    if (split.length > Table.numEditableColumns) {
                        split[4] = split[4].concat("," + split[5]);
                        split[5] = split[6];
                        split[6] = split[7];
                        pos = pos - 1;
                    }

                    split[4] = FileHandler.urlReplace(split[4]);
                    Table.addUniversity(split);

                    for (int i = 0; i < split.length; i++) { args[i] = split[i]; }

                    args[pos - 2] = "Delete";
                    args[pos - 1] = "Edit";

                    Table.addToTable(args);
                }
            } catch (NullPointerException e) {
                Table.logger.warning("NullPointerException raised");
                System.err.println("FileHandler not found");
            }
        } catch (IOException e) {
            String hint;
            try { hint = "Current dir is: " + new java.io.File(".").getCanonicalPath(); }
            catch (Exception local) { hint = local.getLocalizedMessage(); }

            throw new FileNotFoundException(e.getLocalizedMessage() + "\n" + hint);

        } finally {
            if (reader != null) {
                try { reader.close(); }
                catch (IOException e) {
                    Table.logger.warning("IOException raised");
                    System.err.println(e.getLocalizedMessage());
                }
            }
        }
        Table.updateTotalNumberLines();
        System.out.println(Table.universities.size());
    }



    public static String urlReplace(String str) {

        int i = str.indexOf("www");
        str = str.substring(i + 4);
        str = str.replace("\\", "/");

        if (str.endsWith("/")) { str = str.substring(0, str.length() - 1); }

        return str.replaceAll(",", "");
    }

    public String determineFileTree(FileTree fileTree, JFileChooser fc) {

        String append = "";
        switch (fileTree) {
            case FILE:
                fc.setFileSelectionMode(JFileChooser.FILES_ONLY);
                fc.addChoosableFileFilter(
                        new FileNameExtensionFilter("file extension", "csv"));
                break;
            case FOLDER:
                fc.setFileSelectionMode(JFileChooser.DIRECTORIES_ONLY);
                append = "/";
                break;
        }

        return append;
    }

    public String getPath(FileTree fileTree) {

        String path = null;
        String append;
        JFileChooser fc = new JFileChooser(FileSystemView.getFileSystemView().getHomeDirectory());

        // determine if folder or file, append will have "/" otherwise none
        append = determineFileTree(fileTree, fc);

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