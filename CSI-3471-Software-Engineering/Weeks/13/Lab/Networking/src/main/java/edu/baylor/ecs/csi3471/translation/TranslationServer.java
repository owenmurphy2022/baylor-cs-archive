package edu.baylor.ecs.csi3471.translation;

import java.io.BufferedReader;
import java.io.IOException;
import java.io.InputStreamReader;
import java.io.PrintWriter;
import java.net.ServerSocket;
import java.net.Socket;

public class TranslationServer {
    public static void main(String[] args) {

        if (args.length != 1) {
            System.err.println("Usage: java TranslationServer <port number>");
            System.exit(1);
        }

        int port = Integer.parseInt(args[0]);

        try (
                ServerSocket serverSocket = new ServerSocket(port);
                Socket clientSocket = serverSocket.accept();
                PrintWriter sockOut = new PrintWriter(clientSocket.getOutputStream(), true);
                BufferedReader sockIn = new BufferedReader(new InputStreamReader(clientSocket.getInputStream()))
            )
        {

            System.out.println("client connected");
            String outputLine, inputLine;

            // Initiate conversion with client
            TranslationProtocol translationProtocol = new TranslationProtocol();
            outputLine = translationProtocol.processInput(null);
            sockOut.println(outputLine);

            while ((inputLine = sockIn.readLine()) != null) {
                outputLine = translationProtocol.processInput(inputLine);
                sockOut.println(outputLine);
            }

        } catch (IOException e) {
            System.out.println("Exception caught when trying to listen on port "
                    + port + " or listening for a connection");
            System.out.println(e.getMessage());
        }
    }
}
