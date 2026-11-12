/*
file: ShoppingCart.java
author: Owen Murphy
assignment title: lab4 - Collections
assignment description: Learn the use and power of Java Collections Framework.
due date: September 18, 2020
date created: September 17, 2020
date last modified: September 18, 2020
 */

import java.util.*;

public class ShoppingCart {

    private List<Product> cart;

    ShoppingCart(List<Product> other) { this.cart = new ArrayList<>(other); }

    public double calculateTotal(Map<Product, Double> map, double sales) {

        /* Java Collections Framework... incredible!

           This took a while to figure how to do it in essentially one line.
         */

        /* calculate the reduction in sales where applicable  */
        cart.forEach(x -> x.setPrice((map.containsKey(x) ? // conditional
                    x.getPrice() - (x.getPrice() * (map.get(x) / 100.0)) : // if
                    x.getPrice()))); // else

        /* calculate the total of the cart */
        double total = cart.stream().mapToDouble(Product::getPrice).sum();

        /* return the sales tax applied */

        return (total + (total * (sales / 100.0)));
    }

    public Set<Product> searchSaleItems(Set<Product> prodOnSale) {

        /* Finding all the items that are on sale */
        Set<Product> onSale = new HashSet<>(this.cart);

        /* perform intersection of two sets */
        onSale.retainAll(prodOnSale);

        return onSale;
    }

    public void printAscending() {
        List<Product> sortedAsc = new ArrayList<>(this.cart);

        sortedAsc.sort(Product.Ordering.ASCENDING);

        sortedAsc.forEach(x -> System.out.println(x.getName()));
    }

    public void printDescending() {
        List<Product> sortedAsc = new ArrayList<>(this.cart);

        sortedAsc.sort(Product.Ordering.DESCENDING);

        sortedAsc.forEach(x -> System.out.println(x.getName()));
    }


}