/*
file: CalenderExercise.java
author: Owen Murphy
assignment title: Lab 2
assignment description: Demonstrate understanding of String, Array, Calender
due date: September 3, 2020
date created: September 3, 2020
date last modified: Septemeber 3, 2020
 */

package edu.baylor.ecs.csi3471.MurphyOwen.module2;

import java.text.SimpleDateFormat;
import java.util.Calendar;
import java.util.Date;

public class CalenderExercise {

    /*
     * print()
     *
     * method takes in a Calendar object and prints the it in the format indicated
     *
     * paramters:
     *   calender: refernce to Calender object
     *
     * return:
     *   returns nothing
     */
    public static void print(Calendar calender) {

        /* e.g. 2020-08-23 18:59:23 */
        SimpleDateFormat df = new SimpleDateFormat("yyyy-MM-dd hh:mm:ss");

        /* create a date for date of calender passed in */
        Date date = calender.getTime();

        /* format the calender into string */
        String strDate = df.format(date);

        /* print date to console out */
        System.out.println(strDate);
    }

    /*
     * test()
     *
     * this method receives a Calender object and rolls it back ward by two months and
     * then adds two months to it.
     *
     * parameters:
     *   calendar: stores a reference to a Calendar object
     *
     * return:
     *   returns nothing
     */
    public static void test(Calendar calender) {

        /* rolled back by 2 months */
        calender.roll(Calendar.MONTH, -2);

        print(calender);

        /* add 2 months to the calender */
        calender.add(Calendar.MONTH, 2);

        print(calender);

    }

}
