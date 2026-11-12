package edu.baylor.ecs.csi3471.translation;

import java.io.BufferedReader;
import java.io.IOException;
import java.io.InputStreamReader;
import java.io.PrintWriter;
import java.net.Socket;
import java.net.UnknownHostException;

public class TranslationClient {

    public static void main(String[] args) {
        if (args.length != 2) {
            System.err.println("Usage: java EchoClient <host name> <port number>");
            System.exit(1);
        }
        String hostName = args[0];

        int portNumber = Integer.parseInt(args[1]);
        try (
                Socket translationSocket = new Socket(hostName, portNumber);
                PrintWriter out = new PrintWriter(translationSocket.getOutputStream(), true);
                BufferedReader in = new BufferedReader(new InputStreamReader(translationSocket.getInputStream()))
            )
        {
            BufferedReader stdIn = new BufferedReader(new InputStreamReader(System.in));
            String fromServer, fromUser;

            System.out.println("Client: Get synonyms");

            boolean more = false;
            while ((fromServer = in.readLine()) != null) {

                System.out.println("Server: " + fromServer);

                if (more ) {
                    System.out.println("More? [Y/N]");
                }


                fromUser = stdIn.readLine();

                if (fromUser != null && !"N".equals(fromUser.toUpperCase())) {
                    System.out.println("Client: " + fromUser.toLowerCase());
                    more = fromServer.equals("Specify word to get the synonyms for");
                    out.println(fromUser);
                } else {
                    break;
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
