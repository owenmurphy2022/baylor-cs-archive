/*
file: StringExercise.java
author: Owen Murphy
assignment title: Lab 2
assignment description: Demonstrate understanding of String, Array, Calender
due date: September 3, 2020
date created: September 3, 2020
date last modified: Septemeber 3, 2020
 */

package edu.baylor.ecs.csi3471.MurphyOwen.module1;

public class StringExercise {

    /*
     * crazyCase()
     *
     * method takes in a String and capatilizes every other word except if the
     * word begins in an 'i' or 'I'. In that case, it returns the same string
     *
     * parameters:
     *   word: reference to String object
     *
     * return:
     *   String representing the new string or same string
     */
    public String crazyCase(String word) {
        String newStr = ""; // stores String to be returned

        try {

            /* check string is not empty */
            if (!word.isEmpty()) {
                char char1 = Character.toUpperCase(word.charAt(0)); // will be upper case

                /* check string does not contain i at beginning */
                if (char1 != 'I') {
                    for (int i = 0; i < word.length(); i++) {

                        /* convert every other letter to upper case */
                        if (i % 2 == 0) {
                            newStr += Character.toUpperCase(word.charAt(i));
                        } else {
                            newStr += Character.toLowerCase(word.charAt(i));
                        }
                    }
                }

                /* case that the first letter is an 'i' or 'I', thus return same string */
                else {
                    newStr = word;
                }

            } else {
                throw new IllegalArgumentException("Illegal param list");
            }
        } catch (IllegalArgumentException exe) {
            exe.printStackTrace();
        }

        return newStr;
    }

}
