package edu.baylor.ecs.csi3471.lab3.iteration4;

import java.util.ArrayList;
import java.util.Random;

public class CitySimulation {
    public static void main(String args[]) {

        Random rand = new Random();
        ArrayList<Student> studentArrayList = new ArrayList<Student>();
        ArrayList<Person> personArrayList = new ArrayList<Person>();

        int j;
        for (int i = 0; i < 100; i++) {
            j = rand.nextInt(2);

            if (j == 0) {
                studentArrayList.add(new Student());
            } else {
                personArrayList.add(new Person());
            }
        }

        /*
        Student Constructor calls the People constructor at the beginning,
        essentially having the same performance on population variables of each
        just, in this case, more explicit.
         */
        System.out.println("# of people in city: " + Person.getPopulation());
        System.out.println("# of students in city: " + Student.getPopulation());
        System.out.println();

        Student stu1 = new Student();
        Student stu2 = new Student();

        stu1.setName("Tomas");
        stu2.setName("Tomas");
        stu1.setGpa(2);
        stu2.setGpa(2);
        stu1.setId(1);
        stu2.setId(1);

        /* using '==' operator defined by Java, returns false */
        System.out.println("Compare stu1 w/ stu2 ('=='):      " + (stu1 == stu2));

        /* using .equal(Object obj) that is override in Student class */
        System.out.println("Compare stu1 w/ stu2 (.equal):    " + stu1.equals(stu2));

        /* using hashCode() method that is override in Student class */
        System.out.println("Compare stu2 w/ stu2 (hashCode(): " + (stu1.hashCode() == stu2.hashCode()));

    }
}


