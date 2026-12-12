package edu.baylor.ecs.csi3471.universities;

import java.util.Objects;

public class University {

    public University() { }

    public University(int id, String name, String city, String abbr, String url, int md_earn, double grad_debt) {
        this.id = id;
        this.name = name;
        this.city = city;
        this.abbr = abbr;
        this.url = url;
        this.md_earn = md_earn;
        this.grad_debt = grad_debt;
    }

    public University(int id, String name, String city, String abbr, String url) {
        this.id = id;
        this.name = name;
        this.city = city;
        this.abbr = abbr;
        this.url = url;
    }

    public int getId() { return id; }

    public void setId(int id) { this.id = id; }

    public String getName() { return name; }

    public void setName(String name) { this.name = name; }

    public String getCity() { return city; }

    public void setCity(String city) { this.city = city; }

    public String getAbbr() { return abbr; }

    public void setAbbr(String abbr) { this.abbr = abbr; }

    public String getUrl() { return url; }

    public void setUrl(String url) { this.url = url; }

    public int getMd_earn() { return md_earn; }

    public void setMd_earn(int md_earn) { this.md_earn = md_earn; }

    public double getGrad_debt() { return grad_debt; }

    public void setGrad_debt(double grad_debt) { this.grad_debt = grad_debt; }

    private int id;
    private String name;
    private String city;
    private String abbr;
    private String url;

    private int md_earn;
    private double grad_debt;

    @Override
    public boolean equals(Object o) {
        if (this == o) return true;
        if (o == null || getClass() != o.getClass()) return false;
        University that = (University) o;
        return id == that.id;
    }

    @Override
    public int hashCode() { return Objects.hash(id); }
}
