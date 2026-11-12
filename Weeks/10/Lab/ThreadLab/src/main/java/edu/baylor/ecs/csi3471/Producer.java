package edu.baylor.ecs.csi3471;

public class Producer extends Thread {
    private CubbyHole cubbyhole;
    private int number;

    public Producer(CubbyHole c, int number) {
        cubbyhole = c;
        this.number = number;
    }

    public void run() {
        for (int i = 0; i < ProduceConsumerTest.NUM_PRODUCTS; i++) {
            cubbyhole.put(i);
            System.out.println("Producer #" + this.number + " put: " + i+" :: "+System.currentTimeMillis());

        }
    }
}
