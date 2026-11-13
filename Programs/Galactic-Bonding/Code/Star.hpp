/*
 file: Star.hpp
 author: Owen Murphy
 assignment title: Galactic Bonding
 assignment description: Need the find # of constellations given the stars
    and all their coordinates.
 due date: November 2, 2020
 date created: October 25, 2020
 date last modified: November 2, 2020
 */

#ifndef Star_hpp
#define Star_hpp

#include <iostream> // cin, cout, operator<<, operator>>
#include <string>   // string, getline()
#include <vector>   // vector<type>
#include <ostream>  // ostream
#include <sstream>  // stringstream

#include "disjointSet.hpp"
#include "Edge.hpp"

using namespace std;

const int MAX_STARS = 1000;

class Star {
private:
    int id;
    double x, y;
    
public:
    
    /*
     Star()
     
     default constructor does nothing
     
     paramters:
        none
     
     return:
        none
     */
    Star(void) {
        // do nothing
    }
    
    /*
     Star()
     
     Constructor set to initialize the star with coordinates and unique id
     
     parameters:
        int: unique id
        double: x-coord
        double: y-coord
     
     return:
        nothing
     */
    Star(int i,double x, double y) : id(i), x(x), y(y) {} // initializer list
    
    /*
     getX()
     
     return:
        x-coord data member
     */
    double getX() { return this->x; }
    
    /*
     getY()
     
     return:
        x-coord data member
     */
    double getY() { return this-> y; }
    
    /*
     getid()
     
     return:
        id data member
     */
    int getid() { return this->id; }
    
    /*
     toString()
     
     used for debugging purposes. prints the data members
    
     parameters:
        none
     
     return:
        string hold the representation of data members
     */
    string toString();
    
};


/*
 readInStars()
 
 helper function that reads in a stars from input and adds each star the the
 vector of stars
 
 parameters:
    istream &: referenced input stream to read from std::in
    vector<Star> &: referenced vector of stars to add stars to
 
 return:
    returns the number max distance D 2 stars can be distanced in order to be
        considered as same constellation
 */
double readInStars(istream &is, vector<Star> &stars);

/*
 disanceFormula()
 
 helper function calculates the distance between two stas on a plan of R^2
 
 parameters:
    Star &: reference to a Star object
    Star &: reference to a Star object
 
 return:
    double representing the distance between two stars on 2-D plane in Cartesian coordinate
        system
 */
double distanceFormula(Star &, Star &);

/*
 findAllEdges()
 
 helper function that finds all edge between edge star
 
 paramters:
    vector<Edge> &: reference to vector of Edges
    vector<Star> &: reference to vector of Stars
 
 return:
    nothing
 */
void findAllEdges(vector<Edge> &, vector<Star> &);




#endif /* Star_hpp */
