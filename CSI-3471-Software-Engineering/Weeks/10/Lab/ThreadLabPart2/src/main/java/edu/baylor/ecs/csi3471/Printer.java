package edu.baylor.ecs.csi3471;

import java.io.IOException;
import java.io.InputStream;
import java.util.logging.LogManager;
import java.util.logging.Logger;

public class Printer {

    static int count = 1;

    private static Logger logger = Logger.getLogger(Printer.class.getName());

    static {
        try {
            InputStream configFile = Printer.class.getClassLoader().getResourceAsStream("logger.properties");
            LogManager.getLogManager().readConfiguration(configFile);
            assert configFile != null;
            configFile.close();
        } catch (IOException ex) {
            System.out.println("WARNING: Could not open configuration file");
            System.out.println("WARNING: Logging not configured (console output only)");
        }
        logger.info("starting the app");
    }

    protected synchronized void print(Thread t) {
        while (count != t.getId()) {
            try {
                wait();
            } catch (InterruptedException e) {
                logger.info(e.getLocalizedMessage());
            }
        }
        System.out.println(t.getId());
        count++;
        notifyAll();
    }

}
