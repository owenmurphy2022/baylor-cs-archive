/*
file: Tester.java
author: Owen Murphy
assignment title: Java Lab 5.1
due date: 09/22/2020
 */

package edu.baylor.ecs.csi3471;

import java.io.BufferedReader;
import java.io.File;
import java.io.FileNotFoundException;
import java.io.FileReader;
import java.io.IOException;
import java.util.*;

public class Tester {

	private static final int FILE_NAME = 1;
	private static final int OPTION = 0;

	private static int readOption(String[] args) {
		Integer option = null;

		if (args.length != 2) {
			System.err.println("USAGE: java Tester <filename>");
			System.exit(1);
		} else {
			try {
				option = Integer.parseInt(args[OPTION]);
			} catch (NumberFormatException e) {
				System.err.println("call as java Tester <filename>");
				System.exit(1);
			}
		}
		return option;
	}

	/*
	 * public static Collection<Make> populateSet(Collection<Make> set, String[]
	 * line){ //check the collection for existing make }
	 */

	private static Set<Make> loadCSV(String file) throws FileNotFoundException {
		BufferedReader reader = null;
		try {
			// ok, this is much faster than scanner :)
			reader = new BufferedReader(new FileReader(new File(file)));
			String line1 = null, line2 = null;
			Set<Make> makes = new TreeSet<>();

			System.out.println(reader.readLine());
			System.out.println(reader.readLine());

			while ((line1 = reader.readLine()) != null) {
				boolean duplicate = false;

				line2 = reader.readLine();
				while (line1.equals(line2)) {
					duplicate = true;

					line2 = reader.readLine();
				}
				if (duplicate) {
					line1 = line2;
				}

				String[] split = line1.split(",");

				Make make = new Make(split);

				makes = make.creatorPattern(split, makes);
			}

			return makes;
		} catch (IOException e) {
			String hint = "";
			try {
				hint = "Current dir is: " + new File(".").getCanonicalPath();
			} catch (Exception local) {
				hint = local.getLocalizedMessage();
			}

			throw new FileNotFoundException(e.getLocalizedMessage() + "\n" + hint);

		} finally {
			if (reader != null) {
				try {
					reader.close();
				} catch (IOException e) {
					System.err.println(e.getLocalizedMessage());
				}
			}
		}

	}

	public static void main(String[] args) {
		int option = readOption(args);

		Set<Make> makes = null;
		try {
			makes = loadCSV(args[FILE_NAME]);

			makes.forEach(x -> {
				System.out.println(x.getMakeName());
				x.getSettings().forEach(y -> {
					System.out.println(y.toString());
				});
			});

		} catch (FileNotFoundException e) {
			System.err.println(e.getLocalizedMessage());
			System.exit(1);
		}
	}
}
