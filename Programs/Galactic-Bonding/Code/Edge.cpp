/*
 file: Edge.cpp
 author: Owen Murphy
 assignment title: Galactic Bonding
 assignment description: Need the find # of constellations given the stars
    and all their coordinates.
 due date: November 2, 2020
 date created: October 25, 2020
 date last modified: November 2, 2020
 */

#include "Edge.hpp"

Edge::Edge(int t, int f, double w) {
    this->to = t;
    this->from = f;
    this->weight = w;
}

void Edge::setWeight(double w) {
    this->weight = w;
}

void Edge::setTo(int n) {
    this->to = n;
}

void Edge::setFrom(int n) {
    this->from = n;
}

int Edge::getTo() {
    return this->to;
}

int Edge::getFrom() {
    return this->from;
}

double Edge::getWeight() {
    return this->weight;
}

string Edge::toString() {
    stringstream oStream;
    
    oStream << this->to << " - " << this->from;
    oStream << ": " << this->weight;
    
    return oStream.str();
}
