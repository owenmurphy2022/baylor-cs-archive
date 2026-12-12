package edu.baylor.ecs.csi3471.translation;

import javax.net.ssl.HttpsURLConnection;
import java.io.BufferedReader;
import java.io.IOException;
import java.io.InputStreamReader;
import java.net.URL;

public class TranslationProtocol {

    private enum STATE {
        WAITING,
        ASK_FOR_WORD
    }

    private STATE state = STATE.WAITING;


    public String processInput(String input) throws IOException {
        String output = null;

        if (state == STATE.WAITING) {
            output = "Specify word to get the synonyms for";
            state = STATE.ASK_FOR_WORD;
        }

        else if (state == STATE.ASK_FOR_WORD){
            output = processInputWithDictionary(input);
            state = STATE.WAITING;
        }

        return output;
    }

    public static String processInputWithDictionary(String input) throws IOException {

        StringBuilder output = new StringBuilder();

        URL url = new URL("https://od-api.oxforddictionaries.com/api/v2/entries/en-gb/" + input);
        HttpsURLConnection urlConnection = (HttpsURLConnection) url.openConnection();
        urlConnection.setRequestProperty("Accept", "application/xml");
        urlConnection.setRequestProperty("app_id", "17e167b7");
        urlConnection.setRequestProperty("app_key", "b96c33974a404921d50b5d56ddc61107");
        System.out.println(urlConnection.getURL());
        BufferedReader in = new BufferedReader(new InputStreamReader(urlConnection.getInputStream()));

        String inputLine;

        boolean added = false;
        while ((inputLine = in.readLine()) != null) {

            inputLine = inputLine.replaceAll("\\s", "");

            if (inputLine.equals("<synonyms>")) {
                inputLine = in.readLine();
                inputLine = in.readLine();

                inputLine = processTextXML(inputLine);
                added = true;
                output.append(inputLine).append(", ");
            }
        }

        if (added) {
            output = new StringBuilder(output.substring(0, output.length() - 2));
        } else {
            output.append("No synonyms for: ").append(input);
        }

        return output.toString();
    }

    public static String processTextXML(String input) {
        String result;

        int index = input.indexOf('>');
        result = input.substring(index + 1);
        index = result.indexOf('<');
        result = result.substring(0, index);

        return result;
    }

    public static void main(String[] args) throws IOException {

        BufferedReader reader = new BufferedReader(new InputStreamReader(System.in));
        String line, out;
        TranslationProtocol t = new TranslationProtocol();

        out = t.processInput(null);

        while ((line = reader.readLine()) != null) {
            System.out.println("Server: " + out);
            out = t.processInput(line);

        }
    }

}
