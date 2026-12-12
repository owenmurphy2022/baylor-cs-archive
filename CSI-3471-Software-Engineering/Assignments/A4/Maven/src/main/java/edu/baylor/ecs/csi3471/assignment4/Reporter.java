/*
file:Reporter.java
author: Owen Murphy
assignment title: A4 - Collections & CSV
assignment description: practice using (Group By)
due date: September 26, 2020
date created: September 25, 2020
date last modified: September 26, 2020
 */

package edu.baylor.ecs.csi3471.assignment4;

import java.io.FileNotFoundException;
import java.util.*;
import java.io.File;

public class Reporter {
    public static void main(String[] args) throws FileNotFoundException {

        /* Check if the right number of parameters are passed as command line arguments */
        if (args == null || args.length != 2) {
            System.out.println("syntax is Reported <file path> <1-3>");
            System.exit(0);
        }

        /* open file handle */
        Scanner scanner = new Scanner(new File(args[0]));

        /* Reading the report type */
        int reportType = Integer.parseInt(args[1]);
        List<Institution> institutionList = new ArrayList<>();
        boolean foundTech;  // holds whether an institution has the string "tech" in it

        System.out.println("---");

        /* read in the file */
        while (scanner.hasNextLine()) {
            foundTech = false;  // default is not tech
            String line = scanner.nextLine();
            String []split = line.split(",");

            /* If the report type is '1' then we are checking if 'tech' is in institution name */
            if (reportType == 1) {
                foundTech = Institution.find_tech(split[3]);
            }

            /* If not 'tech' in the name, then read, o.w. skip the row */
            if (!foundTech) {
                institutionList.add(new Institution(split[3], split[4], split[5], split[6]));
            }
        }
        System.out.println("---");
        System.out.println("size: " + institutionList.size() + "\n");

        if (reportType == 1) {
            Institution.printReport1(institutionList);
        } else if (reportType == 2) {
            Institution.printReport2(institutionList);
        } else if (reportType == 3) {
            Institution.printReport3(institutionList);
        }

        /* the .close will have no effect if exception is thrown */
        scanner.close(); // this seems like a bad idea, what if exceptions is thrown?
    }
}
