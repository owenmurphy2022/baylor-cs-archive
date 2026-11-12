/*
file: CSVParser.java
author: Owen Murphy
assignment title: Assignment II - parsing a CSV file
assignment description: write a program in Java that will take as input from the
    command line the contents of a file and print the following:
    1. print out the name of the person with the longest workout session (parse date)
    2. print out the heaviest person name
    3. print out the person with the highest consumption of vitamin C.
    4. print number of people and the average weight
due date: September 5, 2020
date created: September 1, 2020
date last modified: September 5, 2020
*/

import java.text.DateFormat;
import java.text.ParseException;
import java.text.SimpleDateFormat;
import java.util.Date;
import java.util.Scanner;
import java.util.concurrent.TimeUnit;

/**
 * @author Owen Murphy
 * @version 1.0
 */
public class CSVParser {

    /**
     * main method defines the CSV parser application
     * @param args list of command line arguments
     */
    public static void main(String[] args) throws ParseException {

        // Data Abstraction
        String line;                // stores the line from input
        String []temp;              // stores result of .split()
        int numPeople = 0;          // stores  total number of people
        String seshPerson = "";     // stores name of person with longest workout session
        String heavyPerson = "";    // stores name of heaviest Person
        String C_Person = "";       // stores person with highest vitamin C intake
        float totalWeight = 0;      // stores total weight
        float longestSesh = -1;     // stores longest workout session
        float heaviestP = -1;       // stores heaviest person
        float highestC = -1;        // stores highest vitamin C consumption
        float currWeight;           // stores temp weight
        float currDur;              // stores temp workout session
        float currCTake;            // stores temp vitamin C intake


        /* setting up text scanner to parse a string */
        Scanner scanner = new Scanner(System.in);
        System.out.println("---");

        scanner.nextLine();         // discard first line

        /* start processing the lines, storing each in their respective arrays */
        while (scanner.hasNextLine()) {

            /* get next line from input */
            line = scanner.nextLine();

            /* stores each field */
            temp = line.split(",");

            /* stripping quotes off strings if there are any */
            for (int i = 0; i < temp.length; i++) {
                line = temp[i].replace("\"", "");
                temp[i] = line;
            }

            /* retrieve heaviest person */
            currWeight = Float.parseFloat(temp[3]);
            if (currWeight > heaviestP) {
                heavyPerson = temp[0];
                heaviestP = currWeight;
            }

            /* retrieve longest workout session */
            String start = temp[5], end = temp[6];
            currDur = workDur(start, end);
            if (currDur > longestSesh) {
                longestSesh = currDur;
                seshPerson = temp[0];
            }

            /* retrieve vitamin C */
            currCTake = vitaminC(temp[7]);
            if (currCTake > highestC) {
                highestC = currCTake;
                C_Person = temp[0];
            }

            totalWeight += currWeight;
            numPeople++;
        }

        scanner.close();

        /* print results only if file was not empty */
        if (numPeople > 0) {
            System.out.println("Longest workout session is: " + seshPerson);
            System.out.println("heaviest person is: " + heavyPerson);
            System.out.println("Consumed the most vitamin C is: " + C_Person);
            System.out.println("Number of People is: " + numPeople);
            System.out.println("Average weight is: " + totalWeight / numPeople);
        } else {
            System.out.println("File is empty.\n");
        }

        System.out.println("---");
    }

    /**
    * method takes in String and extracts middle value containing vitamin C
    * consumption
    * @param str stores reference to String 
    * @return integer representing the vitamin C consumption
     */
    public static int vitaminC(String str) {
        int indexOne = str.indexOf('/');
        int indexTwo = str.lastIndexOf('/');

        return Integer.parseInt(str.substring(indexOne+1, indexTwo));
    }

    /**
    * method takes start and end dates and calculates the duration of workout
    * @param start stores start date of workout
    * @param end stores end date of workout
    * @return long value representing the duration of workout in MINUTES
    */
    public static long workDur(String start, String end) throws ParseException {
        DateFormat dateForm = new SimpleDateFormat("MM/dd/yy HH:mm");
        Date startDate = dateForm.parse(start);
        Date endDate = dateForm.parse(end);

        long timeDiff = endDate.getTime() - startDate.getTime();

        timeDiff = TimeUnit.MILLISECONDS.toMinutes(timeDiff);  // in MINUTES

        return timeDiff;
    }
}