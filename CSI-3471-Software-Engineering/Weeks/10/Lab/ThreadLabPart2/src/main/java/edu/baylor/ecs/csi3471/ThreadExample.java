package edu.baylor.ecs.csi3471;

public class ThreadExample extends Thread {

    private Printer print;
    private long id;

    ThreadExample(int n, Printer printer) {
        this.print = printer;
        this.id = n;
    }

    @Override
    public long getId() {
        return id;
    }

    void printID() {
        System.out.println("id: " + this.id);
    }

    public synchronized void run() {
        print.print(this);
    }
}

