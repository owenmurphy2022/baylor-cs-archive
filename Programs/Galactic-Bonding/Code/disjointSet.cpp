/*
 file: disjointSet.cpp
 author: Owen Murphy
 assignment title: Galactic Bonding
 assignment description: Need the find # of constellations given the stars
    and all their coordinates.
 due date: November 2, 2020
 date created: October 25, 2020
 date last modified: November 2, 2020
 */

#include "disjointSet.hpp"


disjointSet::disjointSet () {
    this->pset.assign(MAX_STARS, 0);
}

void disjointSet::initSet(int N) {
    for (int i = 0; i < N; i++) {
        this->pset[i] = i;
    }
}

int disjointSet::findSet(int i) {
    if (this->pset[i] == i) {
        return i;
    } else {
        return (this->pset[i] = findSet(this->pset[i]));
    }
}

bool disjointSet::isSameSet(int i, int j) {
    return findSet(i) == findSet(j);
}

void disjointSet::unionSet(int i, int j) {
    this->pset[findSet(i)] = findSet(j);
}

int disjointSet::countSets(int N) {
    int count = 0;
    
    for(size_t i = 0; i < N; i++) {
        if (pset[i] == i) {
            count++;
        }
    }
    return count++;
}
