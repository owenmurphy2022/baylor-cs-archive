package edu.baylor.ecs.csi3471;

public class ProduceConsumerTest {

    static int NUM_PRODUCTS = 1000;

    public static void main(String args[]) throws InterruptedException {

        CubbyHole c = new CubbyHole();
        Producer p1 = new Producer(c, 1);
        Consumer c1 = new Consumer(c, 1);
        p1.start();
        p1.interrupt();
        // just a stressProd
        Thread.sleep(500);
        c1.start();
    }
}
