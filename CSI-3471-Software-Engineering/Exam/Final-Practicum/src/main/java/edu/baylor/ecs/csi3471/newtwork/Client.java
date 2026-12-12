package edu.baylor.ecs.csi3471.newtwork;

import java.io.BufferedReader;
import java.io.IOException;
import java.io.InputStreamReader;
import java.io.PrintWriter;
import java.net.Socket;

public class Client {

    public static void main(String[] args) {
        if (args.length != 2) {
            System.err.println("Usage: java EchoClient <host name> <port number>");
            System.exit(1);
        }

        String hostName = args[0];
        int portNumber = Integer.parseInt(args[1]);

        try (
                Socket listSocket = new Socket(hostName, portNumber);
                PrintWriter out = new PrintWriter(listSocket.getOutputStream(), true);
                BufferedReader in = new BufferedReader(new InputStreamReader(listSocket.getInputStream()))
            )
        {
            BufferedReader stdIn = new BufferedReader(new InputStreamReader(System.in));
            String fromServer, fromUser;

            System.out.println("Client: List Reports");

            while ((fromServer = in.readLine()) != null) {

                System.out.println("Server: " + fromServer);

                if ((fromUser = stdIn.readLine()) != null) {
                    if (fromUser.equalsIgnoreCase("End")) { break; }

                    System.out.println("Client: " + fromUser.toLowerCase());
                    out.println(fromUser);
                }
            }
        } catch (IOException e) {
            System.out.println("Couldn't get I/O for the connection to " + hostName);
            System.exit(1);
        }
    }
}
