/*
 file: disjointSet.hpp
 author: Owen Murphy
 assignment title: Galactic Bonding
 assignment description: Need the find # of constellations given the stars
    and all their coordinates.
 due date: November 2, 2020
 date created: October 25, 2020
 date last modified: November 2, 2020
 */

#ifndef disjointSet_hpp
#define disjointSet_hpp

#include "Star.hpp"
#include "Edge.hpp"

/*
 this code was provided by Dr. Michael Poor of Baylor University
 */
class disjointSet {
    
private:
    std::vector<int> pset;
    
public:

    disjointSet ();
    
    void initSet(int N);
    
    int findSet(int i);
    
    bool isSameSet(int i, int j);
    
    void unionSet(int i, int j);
    
    int countSets(int N);
    
};

#endif /* disjointSet_hpp */

