package edu.baylor.ecs.csi3471.iceCream;

import java.util.*;

public class IceCreamProtocol {

    private enum STATE {
        WAITING,
        ASKED_ICE_CREAM,
        ASKED_PAYMENT,
        PAYMENT_SUFFICIENT
    }

    private STATE state = STATE.WAITING;
    private String iceCreamChoice = null;
    private int userPayment = 0;

    Map<String, Integer> iceCreamAndCost = new HashMap<String, Integer>() {{
       put("vanilla", 2);
       put("chocolate", 2);
       put("lemon", 1);
    }};

    public String processInput(String theInput) {
       String theOutput = null;

       // Waiting
       if (state == STATE.WAITING) {
           theOutput = "Hey, what Ice Cream can I offer?";
           state = STATE.ASKED_ICE_CREAM;
       }

       // asked for ice cream
       else if (state == STATE.ASKED_ICE_CREAM) {

           Set<String> iceCreamSet =  iceCreamAndCost.keySet();

           if (iceCreamChoice != null) {
               userPayment += Integer.parseInt(theInput.substring(1));
               state = STATE.ASKED_PAYMENT;
           }
           else if (!iceCreamSet.contains(theInput.toLowerCase())) {
               theOutput = "The 3 options are" + iceCreamSet.toString() + ". What Ice Cream can I offer??";
               state = STATE.ASKED_ICE_CREAM;
           } else {
               theOutput = "$" + (iceCreamAndCost.get(theInput.toLowerCase()) - userPayment) +
                       ", please";
               state = STATE.ASKED_PAYMENT;
               iceCreamChoice = theInput.toLowerCase();
           }
       }

       // asked for payment
       else if (state == STATE.ASKED_PAYMENT) {
           String paymentString = null;
           int cost = 0;

           boolean validInput = true;
           if (theInput.charAt(0) != '$') {
               validInput = false;
           } else {
               paymentString = theInput.substring(1);
               cost = iceCreamAndCost.get(iceCreamChoice);
           }

           if (validInput && checkNumber(paymentString)) {
               int payment = Integer.parseInt(paymentString);
               userPayment += payment;

               if (cost == userPayment) {
                   theOutput = "great you have an exact";
                   state = STATE.PAYMENT_SUFFICIENT;
               } else if (userPayment > cost) {
                   theOutput = "Here $" + (userPayment - cost) + " back";
                   state = STATE.PAYMENT_SUFFICIENT;
               } else {
                   theOutput = "not enough, $" + (cost - userPayment) + " please";
               }
           } else {
               theOutput = "close";
               state = STATE.ASKED_ICE_CREAM;
           }
       }

       // received payment
       else if (state == STATE.PAYMENT_SUFFICIENT) {
           theOutput = "Here you are! Thank you";
       }

       return theOutput;
    }

    public static boolean checkNumber(String input) {
       try {
           int d = Integer.parseInt(input);
           return true;
       } catch (NumberFormatException e) {
           return false;
       }
    }
}
