package edu.baylor.ecs.csi3471.iceCream;

import java.io.BufferedReader;
import java.io.IOException;
import java.io.InputStreamReader;
import java.io.PrintWriter;
import java.net.ServerSocket;
import java.net.Socket;

public class IceCreamServer {

    public static void main(String[] args) {
        if (args.length != 1) {
            System.err.println("Usage: java KnockKnockServer <port number>\"");
            System.exit(1);
        }

        int portNumber = Integer.parseInt(args[0]);


        try (ServerSocket serverSocket = new ServerSocket(portNumber)) {

            while (true) {
                Socket clientSocket = serverSocket.accept();
                PrintWriter sockOut = new PrintWriter(clientSocket.getOutputStream(), true);
                BufferedReader sockIn = new BufferedReader(new InputStreamReader(clientSocket.getInputStream()));

                System.out.println("client connected");
                String inputLine, outputLine;

                // Initiate conversation with client
                IceCreamProtocol iceCreamProtocol = new IceCreamProtocol();
                outputLine = iceCreamProtocol.processInput(null);



                sockOut.println(outputLine);
                while ((inputLine = sockIn.readLine()) != null) {
                    outputLine = iceCreamProtocol.processInput(inputLine);
                    sockOut.println(outputLine);
                }
                System.out.println("client disconnected");
            }
        } catch(IOException e){
            System.out.println("Exception caught when trying to listen on port "
                    + portNumber + " or listening for a connection");
            System.out.println(e.getMessage());
        }
    }
}
