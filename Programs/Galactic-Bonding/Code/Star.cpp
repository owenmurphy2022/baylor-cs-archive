/*
 file: Star.cpp
 author: Owen Murphy
 assignment title: Galactic Bonding
 assignment description: Need the find # of constellations given the stars
    and all their coordinates.
 due date: November 2, 2020
 date created: October 25, 2020
 date last modified: November 2, 2020
 */

#include "Star.hpp"
#include <cmath>

string Star::toString() {
    ostringstream stream;
    
    stream << "star " << id << " (" << x << ", " << y << ")";
    
    return stream.str();
}

double readInStars(istream &is, vector<Star> &stars) {
    int numStars;       // hold total # stars in test case
    double D, x, y;     // holds D max distance and (x,y) coordinates
    
    is >> numStars >> D;    // read in values
    
    // looping over every star
    for (int i = 0; i < numStars; i++) {
        is >> x >> y;   // read in (x,y) coordinates)

        stars.push_back(Star(i, x, y)); // add start to vector
    }
    
    return D;
}

double distanceFormula(Star& s1, Star& s2) {
    return sqrt((pow(s1.getX() - s2.getX(),2) + pow(s1.getY() - s2.getY(), 2)));
}

void findAllEdges(vector<Edge> &edges, vector<Star> &stars) {
    
    // this will be longest operation running in O(n^2), n # of stars
    // take star and compare it with every other star to finding the distance or
    // weight of each edge for a pair of stars
    for (int i = 0; i < stars.size() - 1; i++) {
        for (int j = i + 1; j < stars.size(); j++) {
            edges.push_back(Edge(stars.at(i).getid(), stars.at(j).getid(), distanceFormula(stars.at(i), stars.at(j))));
        }
    }
}


