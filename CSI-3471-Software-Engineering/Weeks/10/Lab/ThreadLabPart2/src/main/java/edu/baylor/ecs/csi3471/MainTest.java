package edu.baylor.ecs.csi3471;

import java.io.IOException;

public class MainTest {

    static public int numThreads = 20;

    public static void main(String[] args)  {

        Printer printer = new Printer();
        ThreadExample [] threads = new ThreadExample[numThreads];
        for (int i = 0; i < numThreads; i++) {
            threads[i] = new ThreadExample(i + 1, printer);
        }

        for (int i = 0; i < numThreads; i++) {
            threads[i].start();
        }
    }
}
