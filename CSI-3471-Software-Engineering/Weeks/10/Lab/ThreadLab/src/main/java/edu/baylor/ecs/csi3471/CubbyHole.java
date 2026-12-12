package edu.baylor.ecs.csi3471;

import java.io.IOException;
import java.io.InputStream;
import java.util.LinkedList;
import java.util.Queue;
import java.util.logging.Logger;
import java.util.logging.LogManager;

public class CubbyHole {
    Queue<Integer> sequences = new LinkedList<>();

    private final static Logger LOGGER = Logger.getLogger(CubbyHole.class.getName());

    static {
        try {
            InputStream configFile = CubbyHole.class.getClassLoader().getResourceAsStream("logger.properties");
            LogManager.getLogManager().readConfiguration(configFile);
            //assert configFile != null;
            configFile.close();
        } catch (IOException ex) {
            System.out.println("WARNING: Could not open configuration file");
            System.out.println("WARNING: Logging not configured (console output only)");
        }
        LOGGER.info("starting the app");
        
    }

    public synchronized int get() {

        int val;
        while (sequences.size() <= 0) {
            try {
                wait();
            } catch (InterruptedException e) {
                LOGGER.warning(e.getLocalizedMessage());
            }
        }
        notify();

        val = sequences.remove();
        LOGGER.info("returning " + val + " from get()");
        return val;
    }

    public synchronized void put(int value) {

        while (sequences.size() >= 10) {
            try {
                wait();
            } catch (InterruptedException e) {
                LOGGER.warning(e.getLocalizedMessage());
            }
        }

        LOGGER.info("Adding " + value + " to queue");
        sequences.add(value);
        notify();
    }
}
