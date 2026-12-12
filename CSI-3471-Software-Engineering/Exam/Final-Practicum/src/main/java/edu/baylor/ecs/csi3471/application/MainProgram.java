package edu.baylor.ecs.csi3471.application;

import edu.baylor.ecs.csi3471.network.Server;

import edu.baylor.ecs.csi3471.ui.Window;


public class MainProgram {
    public static void main(String[] args) {
        Server server = new Server();


        Window.mainWindow();
    }
}
