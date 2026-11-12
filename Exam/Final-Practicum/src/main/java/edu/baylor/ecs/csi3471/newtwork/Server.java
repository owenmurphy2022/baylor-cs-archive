package edu.baylor.ecs.csi3471.newtwork;

import java.io.PrintWriter;
import java.net.ServerSocket;
import java.net.Socket;
import java.io.IOException;
import java.io.BufferedReader;
import java.io.InputStreamReader;
import java.util.concurrent.ExecutorService;
import java.lang.Runnable;

public class Server {

    public static void main(String[] args) {
        new Server().startServer();
    }

    public void startServer() {
        final ExecutorService clientProcessingPool = Executors.newFixedThreadPool(10);

        Runnable serverTask = e -> {
            try (ServerSocket serverSocket = new ServerSocket(9999)) {
                while (true) {
                    Socket clientSocket = serverSocket.accept();
                    clientProcessingPool
                    PrintWriter sockOut = new PrintWriter(clientSocket.getOutputStream(), true);
                    BufferedReader sockIn = new BufferedReader(new InputStreamReader(clientSocket.getInputStream()));

                    System.out.println("client connected");
                    String outputLine, inputLine;

                    // Initiate conversation with client
                    Protocol protocol = new Protocol();
                    outputLine = protocol.processInput(null);

                    sockOut.println(outputLine);
                    while ((inputLine = sockIn.readLine()) != null) {
                        outputLine = protocol.processInput(inputLine);
                        sockOut.println(outputLine);
                    }
                }
            }
        }
    }

    private class ClientTask implements Runnable {
        private final Socket clientSocket;

        private ClientTask(Socket clientSocket) {
            ths.clientSocket = clientSocket;
        }


    }

    public static void main(String[] args) {
        if (args.length != 1) {
            System.err.println("Usage: java Server <port number>");
            System.exit(1);
        }

        int port = Integer.parseInt(args[0]);

        try (ServerSocket serverSocket = new ServerSocket(port))
        {

            while (true) {
                Socket clientSocket = serverSocket.accept();
                PrintWriter sockOut = new PrintWriter(clientSocket.getOutputStream(), true);
                BufferedReader sockIn = new BufferedReader(new InputStreamReader(clientSocket.getInputStream()));

                System.out.println("client connected");
                String outputLine, inputLine;

                // Initiate conversation with client
                Protocol protocol = new Protocol();
                outputLine = protocol.processInput(null);

                sockOut.println(outputLine);
                while ((inputLine = sockIn.readLine()) != null) {
                    outputLine = protocol.processInput(inputLine);
                    sockOut.println(outputLine);
                }
            }
        } catch (IOException e) {
            System.out.println("Exception caught when trying to listen on port "
            + port + " or listening for a connection");
            System.out.println(e.getMessage());
        }
    }
}
