/*
 * file: maze-proj2.cpp
 * author: Owen Murphy
 * course: CSI 3334
 * assignment: project 2
 * due date: 07-17-2020
 * version 1
 *
 * this file file contains the implementation of maze header file. The job
 * of this cpp file is to store all the valid locations ( i.e. the possible
 * intermediate words from the beg word to the end word.
 */

#include "maze-proj2.h"

Maze::Maze(void) = default;

Location Maze::getStartLocation(void) const {
    return this->startLocation;
}

bool Maze::isValidLocation(const Location &loc) const {
    bool found = false;         // true if found, false o.w.

    /* traverse through the set of validLocations */
    for (auto curr = this->validLocations.begin();
              curr != this->validLocations.end() && !found;
              curr++) {


        found = (loc == *curr);
    }

    return found;
}

bool Maze::isEndLocation(const Location &loc) const {
    return (loc == this->endLocation);
}

istream &operator>>(istream &is, Maze &m) {
    int size;       // stores number # valid Loc's
    Location n;     // stores input in order to insert in set of Locations

    is >> size;     // read and store the size

    /* read in valid locatoins insert in set */
    for (int i = 0; i < size; i++) {
        is >> n;
        m.validLocations.insert(n);
    }

    /* read in beg and end Loc */
    is >> m.startLocation >> m.endLocation;

    return is;
}
