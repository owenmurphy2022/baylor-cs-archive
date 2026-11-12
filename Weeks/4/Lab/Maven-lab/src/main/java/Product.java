/*
file: Product.java
author: Owen Murphy
assignment title: lab4 - Collections
assignment description: Learn the use and power of Java Collections Framework.
due date: September 18, 2020
date created: September 17, 2020
date last modified: September 18, 2020
 */

import java.util.Comparator;
import java.util.Objects;

class Product {
    private double  price;
    private int     id;
    private String  name;

    public void setPrice(double price) { this.price = price; }

    public void setId(int id) { this.id = id; }

    public void setName(String name) { this.name = name; }

    public double getPrice() { return this.price; }

    public int getId() { return this.id; }

    public String getName() { return this.name; }

    @Override
    public boolean equals(Object o) {
        if (this == o) return true;
        if (o == null || getClass() != o.getClass()) return false;
        Product product = (Product) o;
        return Double.compare(product.price, price) == 0 &&
                id == product.id &&
                Objects.equals(name, product.name);
    }

    @Override
    public int hashCode() { return Objects.hash(price, id, name); }

    public enum Ordering implements Comparator<Product> {
        ASCENDING {
            @Override
            public int compare(Product p1, Product p2) {
                return p1.getName().compareTo(p2.getName());
          }
        },
        DESCENDING {
            @Override
            public int compare(Product p1, Product p2) {
                return p2.getName().compareTo(p1.getName());
            }
        };
    }
}