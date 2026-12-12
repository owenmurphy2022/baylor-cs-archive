/*
 file: Edge.hpp
 author: Owen Murphy
 assignment title: Galactic Bonding
 assignment description: Need the find # of constellations given the stars
    and all their coordinates.
 due date: November 2, 2020
 date created: October 25, 2020
 date last modified: November 2, 2020
 */

#ifndef Edge_hpp
#define Edge_hpp

#include <iostream>
#include <sstream>

using namespace std;

class Edge {
private:
    int to;
    int from;
    double weight;
    
public:
    
    /*
     Edge()
     
     parameterized constructor initializes data members to parameters
     
     parameters:
        int: node on one side of edge
        int: node on other side of edge
        double: weight of edge
     
     return:
        none
     */
    Edge(int t, int f, double w);
    
    /*
     setWeight()
     
     sets weight to value passed in
     
     paramters:
        double: weight of edge
     
     return:
        nothing
     */
    void setWeight(double);
    
    /*
     setTo()
     
     sets to node value of edge
     
     paramters:
        int: represent to node value of edge
     
     return:
        nothing
     */
    void setTo(int);
    
    /*
     setFrom()
     
     sets from node value of edge
     
     parameters:
        int: represents from node value of edge
     
     return:
        nothing
     */
    void setFrom(int);
    
    /*
     getTo
     
     return:
        to index of edge
     */
    int     getTo();
    
    /*
     getFrom()
     
     return:
        from data member
     */
    int     getFrom();
    
    /*
     getWeight()
     
     return:
        dobule weight data member
     */
    double  getWeight();
    
    /*
     toString()
     
     used for debugging purposes
     
     parameters:
        none
     
     return:
        string holding representation of data members to be printed to std::out
     */
    string toString();
};



#endif /* Edge_hpp */
