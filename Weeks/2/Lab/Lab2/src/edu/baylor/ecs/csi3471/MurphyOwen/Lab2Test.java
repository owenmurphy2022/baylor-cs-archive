/*
file: Lab2Test.java
author: Owen Murphy
assignment title: Lab 2
assignment description: Demonstrate understanding of String, Array, Calender
due date: September 3, 2020
date created: September 3, 2020
date last modified: Septemeber 3, 2020
 */

package edu.baylor.ecs.csi3471.MurphyOwen;

import edu.baylor.ecs.csi3471.MurphyOwen.module1.StringExercise;
import edu.baylor.ecs.csi3471.MurphyOwen.module2.CalenderExercise;
import edu.baylor.ecs.csi3471.MurphyOwen.module3.Matrix;

import java.util.Calendar;

public class Lab2Test {
    public static void main(String []args) {

        /* width & height of matrix */
        int width = 5, height = 5, width1 = 5, height1 = 5;

        /* declare an object to use method */
        StringExercise string = new StringExercise();
        String printStr;

        /* process strings passed in */
        for (int i = 0; i < args.length; i++) {
            printStr = string.crazyCase(args[i]);
            System.out.println(printStr);
        }

        /* get the current calender date*/
        Calendar calendar = Calendar.getInstance();

        /* call test to test roll by 2 and add by 2 MONTH's */
        CalenderExercise.test(calendar);

        /* matrices used to demonstrate 3 operations, '+' '-' '*' */
        Matrix matrix = new Matrix(width, height);
        Matrix matrix1 = new Matrix(width1, height1);

        /* call the test methods for '+' '-' */
        matrix.testAdd(matrix1);
        matrix.testSub(matrix1);

        /* populating new sizes for matrix */
        width = 1;
        height = 2;
        width1 = 2;
        height1 = 1;

        /* creating new matrices */
        matrix = new Matrix(width, height);
        matrix1 = new Matrix(width1, height1);

        /* test the '*' operation */
        matrix.testMult(matrix1);
    }
}
