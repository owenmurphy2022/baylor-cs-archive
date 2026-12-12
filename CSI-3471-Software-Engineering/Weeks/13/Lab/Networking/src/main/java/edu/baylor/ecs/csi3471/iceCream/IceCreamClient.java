package edu.baylor.ecs.csi3471.iceCream;

import java.io.BufferedReader;
import java.io.IOException;
import java.io.InputStreamReader;
import java.io.PrintWriter;
import java.net.Socket;
import java.net.UnknownHostException;

public class IceCreamClient {

    public static void main(String[] args) {
        if (args.length != 2) {
            System.err.println("Usage: java EchoClient <host name> <port number>");
            System.exit(1);
        }

        String hostName = args[0];
        int portNumber = Integer.parseInt(args[1]);

        try {
            boolean outerDone = false;

            while (!outerDone) {

                boolean innerDone = false;
                Socket icSocket = new Socket(hostName, portNumber);
                PrintWriter out = new PrintWriter(icSocket.getOutputStream(), true);
                BufferedReader in = new BufferedReader(new InputStreamReader(icSocket.getInputStream()));

                BufferedReader stdIn = new BufferedReader(new InputStreamReader(System.in));
                String fromServer, fromUser;

                while (!innerDone && (fromServer = in.readLine()) != null) {

                    if (fromServer.equals("close")) {
                        System.out.println("Server: Sorry, the input was not valid");
                        icSocket.close();
                        innerDone = true;
                    } else {
                        System.out.println("Server: " + fromServer);
                        if (fromServer.startsWith("Here") || fromServer.startsWith("great")) {
                            System.out.println("Server: Here you are! Thank you");
                            System.out.println("Client: Thank you, bye");
                            outerDone = innerDone = true;
                        } else {

                            fromUser = stdIn.readLine();

                            if (fromUser != null) {
                                System.out.println("Client: " + fromUser.toLowerCase());
                                out.println(fromUser);
                            }
                        }
                    }
                }
            }

        } catch (UnknownHostException e) {
            System.err.println("Don't know about host " + hostName);
            System.exit(1);
        } catch (IOException e) {
            System.out.println("Couldn't get I/O for the connection to " + hostName);
            System.exit(1);
        }
    }
}
