/*
file: Institution.Java
author: Owen Murphy
assignment title: A4 - Collections & CSV
assignment description: practice using (Group By)
due date: September 26, 2020
date created: September 25, 2020
date last modified: September 26, 2020
 */

package edu.baylor.ecs.csi3471.assignment4;

import java.util.*;
import java.util.stream.Collectors;

public class Institution {
    private String name;
    private String city;
    private String stateAbbr;
    private String url;

    Institution(String n, String c, String s, String u) {
        this.name = n;
        this.city = c;
        this.stateAbbr = s;
        this.url = u;
    }

    public void setName(String name) { this.name = name; }

    public void setCity(String city) { this.city = city; }

    public void setStateAbbr(String stateAbbr) { this.stateAbbr = stateAbbr; }

    public void setUrl(String url) { this.url = url; }

    public String getName() { return name; }

    public String getCity() { return city; }

    public String getStateAbbr() { return stateAbbr; }

    public String getUrl() { return url; }

    public static boolean find_tech(String str) { return str.toLowerCase().contains("tech"); }

    @Override
    public String toString() {
        return "Institution{" +
                "name='" + name + '\'' +
                ", city='" + city + '\'' +
                ", stateAbbr='" + stateAbbr + '\'' +
                ", url='" + url + '\'' +
                '}';
    }

    public static void printReport1(List<Institution> list) {
        list.sort(Odering.ASCENDING_CITY);
        list.forEach(x -> {
            System.out.println(
                    x.getName() + ',' +
                    x.getCity() + ',' +
                    x.getStateAbbr() + ',' +
                    x.getUrl()
            );
        });
    }

    public static void printReport2(List<Institution> list) {

        /* Grouping Institutions by City */
        Map<String, Long> institutionPerCity = list
                .stream()
                .collect(
                        Collectors.groupingBy(Institution::getCity, Collectors.counting()));

        institutionPerCity = new TreeMap<String, Long>(institutionPerCity);

        institutionPerCity.forEach((x, y) -> System.out.println(x + " -> " + y));
    }

    public static void printReport3(List<Institution> list) {
        Map<String, Long> instByStateValueOrder = new LinkedHashMap<>();

        /* Grouping Institutions by State */
        Map<String, Long> institutionPerState = list
                .stream()
                .collect(
                        Collectors.groupingBy(Institution::getStateAbbr, Collectors.counting()));

        /* Sorting the Institution by Sate by highest # institutions to lowest */
        institutionPerState.entrySet()
                .stream()
                .sorted(Map.Entry.comparingByValue(Comparator.reverseOrder()))
                .forEachOrdered(x -> instByStateValueOrder.put(x.getKey(), x.getValue()));

        instByStateValueOrder.forEach((x, y) -> System.out.println(x + " -> " + y));
    }


    public enum Odering implements Comparator<Institution> {
        ASCENDING_CITY {
            @Override
            public int compare(Institution n1, Institution n2) {
                return n1.getCity().compareTo(n2.getCity());
            }
        }
    }
}
