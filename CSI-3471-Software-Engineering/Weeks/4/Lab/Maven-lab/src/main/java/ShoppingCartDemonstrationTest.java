/*
file: ShoppingCartDemonstration.java
author: Owen Murphy
assignment title: lab4 - Collections
assignment description: Learn the use and power of Java Collections Framework.
due date: September 18, 2020
date created: September 17, 2020
date last modified: September 18, 2020
 */

import java.io.File;
import java.io.FileNotFoundException;
import java.util.*;
import java.util.stream.Collectors;

public class ShoppingCartDemonstrationTest {

    public static void main(String... args) throws FileNotFoundException {
        List<Product> list = new ArrayList<>();
        List<Product> list1 = new ArrayList<>();

        /* Opening a handle to a file name "shoppingCart.csv" */
        Scanner scanner = new Scanner(new File("src/main/resources/shoppingCart.csv"));

        /* Gathering the shopping cart items
        * NOTE: I had to instantiate two separate list of Product objects
        * This is because when trying to make a copy of the original list, the
        * copy gets modified with the original list (provided that the original list was modified*/
        while (scanner.hasNextLine()) {
            Product prod = new Product();
            Product prod1 = new Product();

            String line = scanner.nextLine();

            String[] items = line.split(",");

            prod.setId(Integer.parseInt(items[0]));
            prod.setPrice(Double.parseDouble(items[1]));
            prod.setName(items[2]);
            prod1.setId(Integer.parseInt(items[0]));
            prod1.setPrice(Double.parseDouble(items[1]));
            prod1.setName(items[2]);

            list.add(prod);
            list1.add(prod1);
        }

        /* close handle to file */
        scanner.close();

        /* cart is for calculating total of shopping cart
        * cart1 is for printing the items on sale */
        ShoppingCart cart = new ShoppingCart(list);
        ShoppingCart cart1 = new ShoppingCart(list1);

        /* open handle to file name "reductions.csv" */
        scanner = new Scanner(new File("src/main/resources/reductions.csv"));
        Map<Product, Double> map = new HashMap<>();

        /* gathering items on sale */
        while (scanner.hasNextLine()) {
            Product prod = new Product();

            String line = scanner.nextLine();

            String []items = line.split(",");

            prod.setId(Integer.parseInt(items[0]));
            prod.setPrice(Double.parseDouble(items[1]));
            prod.setName(items[2]);

            map.put(prod, Double.parseDouble(items[3]));
        }

        /* close handle to file */
        scanner.close();

        /* ONLY include items where % reduction x takes values [0, 100] */
        Map<Product, Double> filteredMap = map.entrySet()
                .stream()
                .filter(x -> x.getValue() >= 0 && x.getValue() <= 100)
                .collect(Collectors.toMap(Map.Entry::getKey, Map.Entry::getValue));

        /* print the total of the shopping cart */
        System.out.println("Shopping Cart total is: $" +
                (Math.round(cart.calculateTotal(filteredMap, 7.5) * 100) / 100.0));

        /* find all the items that are on sale */
        Set<Product> onSale = cart1.searchSaleItems(filteredMap.keySet());

        /* Print all the items on sale */
        System.out.println("\nThe items on sale are:");
        onSale.forEach(x -> System.out.println(x.getName()));

        /* print in ascending order, the cart */
        System.out.println("\nPrinting cart in ascending order:");
        cart.printAscending();

        /* print the cart in descending order */
        System.out.println("\nPrinting cart in descending order:");
        cart.printDescending();

    }
}
