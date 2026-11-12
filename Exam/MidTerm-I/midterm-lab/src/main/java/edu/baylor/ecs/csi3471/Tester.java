package edu.baylor.ecs.csi3471;


import java.io.*;
import java.time.Year;
import java.util.*;
import java.util.stream.Collectors;

public class Tester {

    private static final int FILE_NAME = 1;
    private static final int OPTION = 0;

    private static int readOption(String[] args) {
        Integer option = null;
        if (args.length < 2) {
            System.err.println("call as java Tester <1-4> <..>");
            System.exit(1);
        } else {
            try {
                option = Integer.parseInt(args[OPTION]);
            } catch (NumberFormatException e) {
                System.err.println("call as java Tester <1-4> <..>");
                System.exit(1);
            }
        }
        if (option > 4 || option < 1) {
            System.err.println("call as java Tester <1-4> <..>");
            System.exit(1);
        }
        return option;
    }

    private static void option_1(Set<Make> makes) {

        List<String> makeName = new ArrayList<>();
        Map<String, Set<ModelSettings>> map = new TreeMap<>();

        makes.forEach(x -> map.put(x.getMakeName(), x.getSettings()));


        System.out.println("Number of makes: " + makes.size());
        System.out.println("========================");

        Map<String, Set<ModelSettings>> newMap = new TreeMap<>(Collections.reverseOrder());

        newMap.putAll(map);

        newMap.forEach((x, y) -> {
            System.out.println(x + " - num ModelSettings: " + y.size());
            System.out.println("========================");
        });

        makes.forEach(x -> System.out.println(x.toString()));


    }

    private static void option_2(Set<Make> makes, String s1, String s2) {
        System.out.println("Inside Option_2");
        makes.forEach(x -> {

            if (s1.equals("make")) {
                makes.forEach(w -> {
                    if (w.getMakeName().equals(s2)) {
                        System.out.println(w.toString());
                    }
                });
            } else if (s1.equals("model"))  {
                makes.forEach(y -> {
                    y.getSettings().forEach(z -> {
                        if (z.getModel().equals(s2)) {
                            System.out.println(z.toString());
                        }
                    });
                });
            }
        });
    }

    private static void option_3(Set<Make> makes) {

        Map<String, List<Integer>> map = new TreeMap<>();

        makes.forEach(x -> {
            x.getSettings().forEach(y -> {

                if (!map.containsKey(y.getvClass())) {
                    List<Integer> list1 = new ArrayList<>();

                    list1.add(y.getMpg().getAve());

                    map.put(y.getvClass(), list1);
                } else {
                    List<Integer> temp = map.get(y.getvClass());

                    temp.add(y.getMpg().getAve());

                }
            });
        });

        Map<String, Double> newMap = new TreeMap<>();


        map.forEach((key, value) -> newMap.put(
                key,
                value.stream().mapToInt(val -> val).average().orElse(0.0)));

        System.out.println(newMap.size());

        newMap.forEach((x, y) -> {
            System.out.println(x + " -> " + y);
        });
    }

    private static void option_4(Set<Make> makes) {

        System.out.println("Option_4");

        Map<String, Map<Integer, Integer>> newMap = new TreeMap<>();


        makes.forEach(x->{
            x.getSettings().forEach(y -> {
                if (!newMap.containsKey(x.getMakeName())) {
                    newMap.put(x.getMakeName(), new TreeMap<>());
                    Map<Integer, Integer> temp = newMap.get(x.getMakeName());
                    temp.put(y.getYear(), 1);
                } else {
                    Map<Integer, Integer> temp = newMap.get(x.getMakeName());
                    if (!temp.containsKey(y.getYear())) {
                        temp.put(y.getYear(), 1);
                    } else {
                        temp.put(y.getYear(), temp.get(y.getYear()) + 1);
                    }
                }
            });
        });

        newMap.forEach((x,y) -> {
            System.out.print(x + ";");
            y.forEach((a, b) -> {
                System.out.print(a + ";" + b + "\n");
            });
        });

    }

    private static Set<Make> loadCSV(String file) throws FileNotFoundException {
        BufferedReader reader = null;
        try {
            // ok, this is much faster than scanner :)
            reader = new BufferedReader(new FileReader(new File(file)));
            String line1 = null, line2 = null;
            Set<Make> makes = new TreeSet<>();

            /* discard the first two lines */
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
        } catch (FileNotFoundException e) {
            System.err.println(e.getLocalizedMessage());
            System.exit(1);
        }

        if (option == 1) {
            option_1(makes);
        } else if (option == 2) {
            System.out.println("Going into option_2");
            String makeName = args[3];
            String value = args[4];


            option_2(makes, makeName, value);
        } else if (option == 3) {
            option_3(makes);
        } else if (option == 4) {
            option_4(makes);
        }
    }

}