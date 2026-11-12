package edu.baylor.ecs.csi3471.newtwork;

import edu.baylor.ecs.csi3471.menuBar.Report;
import edu.baylor.ecs.csi3471.thread.CountThread;
import edu.baylor.ecs.csi3471.thread.ListThread;
import edu.baylor.ecs.csi3471.ui.Table;
import edu.baylor.ecs.csi3471.universities.University;

import javax.swing.*;
import java.util.ArrayList;
import java.util.HashSet;
import java.util.List;
import java.util.Set;

public class Protocol {

    public static List<University> universities = new ArrayList<>();

    private enum STATE {
        WAITING,
        ASKED,
    }

    private STATE state = STATE.WAITING;

    public String processInput(String input) {
        String output = null;

        if (state == STATE.WAITING) {

            output = "List states | Report for [state] | End";
            state = STATE.ASKED;
        }

        else if (state == STATE.ASKED) {
            output = processOption(input);
        }

        return output;
    }

    public String processOption(String option) {
        String result = null;

        if (option.equalsIgnoreCase("list states")) {
            StringBuilder builder = new StringBuilder();

            Set<String> uniCount = new HashSet<>();


            for (University university : Table.universities) { uniCount.add(university.getName()); }
            System.out.println(uniCount.size());
            for (String str : uniCount) { builder.append(str).append(", "); }

            int index = builder.toString().lastIndexOf(", ");
            if (index != -1) { builder.substring(0, index); }
            System.out.println(builder.toString());
            result = builder.toString();
        }

        else if (option.toLowerCase().startsWith("report for")) {
            int i = option.indexOf("for");
            String state = null;
            option = option.substring(i + 4);
            ListThread stateListThread = new ListThread();
            stateListThread.start();
            List<String> states = ListThread.getStates();
            for (int j = 0; j < states.size() && state == null; j++) {
                if (states.get(j).equals(option)) { state = states.get(j); }
            }

            if (state == null) { throw new IllegalArgumentException(); }
            else {
                CountThread countThread = new CountThread(state);
                Integer c = 0;
                countThread.setCountExt(c);
                countThread.start();
                result = "number of universities: " + c;
            }
        }

        return result;
    }

}
