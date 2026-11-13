/*
 * file: location-proj1.cpp
 * author: Owen Murphy
 * course: CSI 3334
 * assignment: project 1
 * due date: June 26, 2020
 * version 1
 *
 *
 * This file is the implementation of the location header file containing the
 * location object
 */

#include "location-proj1.h"

Location::Location() {
    this->row = -2;
    this->col = -2;
    this->nextDirection = RIGHT;
}

void Location::iterationBegin() {

    /* initialize the direction */
    this->nextDirection = RIGHT;
}

Location Location::iterationCurrent() const {

    /* Creating a neighbor depending of nextDir to take and returning it. */
    Location current(*this);

    switch(this->nextDirection) {
        case 0:
            current.col = this->col + 1;
            current.row = this->row;
            break;
        case 1:
            current.row = this->row + 1;
            current.col = this->col;
            break;
        case 2:
            current.col = this->col - 1;
            current.row = this->row;
            break;
        case 3:
            current.row = this->row - 1;
            current.col = this->col;
            break;
    }

    return current;
}

void Location::iterationAdvance() {

    /* advance the nextDir after going in the currDir */
    switch(this->nextDirection) {
        case 0:
            this->nextDirection = DOWN;
            break;
        case 1:
            this->nextDirection = LEFT;
            break;
        case 2:
            this->nextDirection = UP;
            break;
        case 3:
            this->nextDirection = DONE;
            break;
    }
}

bool Location::iterationDone() const {

    /* true if no more neighbors can be produced, o.w. false, >= 1 neighbors
       unchecked */
    return ((this->nextDirection == DONE));
}

bool Location::operator==(const Location &loc) const {

    /* Returns true if they are same row and col, false otherwise */
    return ((this->row == loc.row) && (this->col == loc.col));
}


ostream &operator<<(ostream &os, const Location &loc) {

    /* Print the row and col */
    os << loc.row << " " << loc.col;
    
    return os;
}

istream &operator>>(istream &is, Location &loc) {

    /* Read in the row and col to data members */
    is >> loc.row >> loc. col;

    return is;
}
