package edu.baylor.ecs.csi3471;

import javax.net.ssl.HttpsURLConnection;
import java.io.BufferedReader;
import java.io.FileNotFoundException;
import java.io.IOException;
import java.io.InputStreamReader;
import java.net.URL;

public class Tets {
    public static void main(String[] args) throws IOException {

        URL url = new URL("https://od-api.oxforddictionaries.com/api/v2/entries/en-gb/" + "hasdf");
        HttpsURLConnection urlConnection = (HttpsURLConnection) url.openConnection();
        urlConnection.setRequestProperty("Accept", "application/xml");
        urlConnection.setRequestProperty("app_id", "17e167b7");
        urlConnection.setRequestProperty("app_key", "b96c33974a404921d50b5d56ddc61107");

        try {
            BufferedReader in = new BufferedReader(new InputStreamReader(urlConnection.getInputStream()));

        } catch (FileNotFoundException e) {
            System.out.println("found exception");
        }

    }
}
