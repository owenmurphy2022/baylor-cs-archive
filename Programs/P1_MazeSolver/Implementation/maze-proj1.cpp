/*
 * file: maze-proj1.cpp
 * author: Owen Murphy
 * course: CSI 3334
 * assignment: project 1
 * due date: June 26, 2020
 * version 1
 *
 *
 * This file is the implementation of the maze header file containing the maze
 * object
 */

#include "maze-proj1.h"
#include "location-proj1.h"

Maze::Maze(void) {

    /* initializing default values for data members */
    this->validLocationCount = 0;
    this->validLocations = NULL;
}

Maze::~Maze() {

    /* free up memory on the heap */
    delete [] this->validLocations;
}


Location Maze::getStartLocation(void) const {
    return this->startLocation;
}

bool Maze::isValidLocation(const Location &loc) const {

    bool found = false;     // indicates if loc is a valid loc

    /* Run through the array of valid locations  */
    for ( int i = 0; i < this->validLocationCount && !found; i++ ) {

        /* found is true if parameter loc is a valid loc */
        found = ((this->validLocations[i]) == loc);// parenthesis are for safety
    }
    return found;
}

bool Maze::isEndLocation(const Location &loc) const {

    /* check if loc passed in is the end location of the maze */
    return (loc == this->endLocation);
}

istream &operator>>(istream &is, Maze &m) {

    /* read in number of valid locations not including end and start */
    is >> m.validLocationCount;

    /* allocate memory on heap for valid locations */
    m.validLocations = new Location[m.validLocationCount];

    /* Reading in # valid locations indicated by first input in file */
    for ( int i = 0; i < m.validLocationCount; i++ ) {

        /* read in a location */
        is >> m.validLocations[i];
    }

    /* reading in the start and end locations */
    is >> m.startLocation >> m.endLocation;

    return is;
}
