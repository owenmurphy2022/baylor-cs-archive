package edu.baylor.ecs.csi3471.lab3.iteration1;

import java.util.ArrayList;
import java.util.Random;

public class CitySimulation {
    public static void main(String args[]) {

        Random rand = new Random();
        ArrayList<Student> studentArrayList = new ArrayList<Student>();
        ArrayList<Person> personArrayList   = new ArrayList<Person>();

        int j;
        for (int i = 0; i < 100; i++) {
            j = rand.nextInt(2);

            if (j == 0) {
                studentArrayList.add(new Student());
            } else {
                personArrayList.add(new Person());
            }
        }
        System.out.println("# of Person created was: " + personArrayList.size());
        System.out.println("# of Student created was: " + studentArrayList.size());
    }
}
