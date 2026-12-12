/*
 * file: process-proj5.cpp
 * author: Owen Murphy
 * course: CSI 3334
 * assignment: program 3
 * due date: July  29, 2020
 * version 1
 *
 * This files is the implementation of the process object
 */

#include "process-proj5.h"

Process::Process(int theId) {

    /* Set default values to data members, id to param */
    this->id            = theId;
    this->deadline      = 0;
    this->requiredTime  = 0;
    this->information   = "";
}

int Process::run(int currentSystemTime) const {

    /* prints information */
    cout << this->information;

    /* Our new system time */
    return currentSystemTime + this->requiredTime;
}

bool Process::canComplete(int currentSystemTime) const {

    /* find time time it WOULD complete */
    currentSystemTime += requiredTime;

    /* true if process can complete by deadline, false o.w. */
    return currentSystemTime <= this->deadline;
}

int Process::getId() const {
    return this->id;
}

bool Process::operator<(const Process &p) const {

    /* sorting deadline from least -> greatest */
    if (this->deadline < p.deadline) {
        return true;
    } else if (this->deadline > p.deadline) {
        return false;
    }

    /* if deadlines r equal, sorting requiredTime from least -> greatest */
    else if (this->requiredTime < p.requiredTime) {
        return true;
    } else if (this->requiredTime > p.requiredTime) {
        return false;
    }

    /* if deadlines & requiredTime r equal, sort by id */
    else return this->id < p.id;
}

istream &operator>>(istream &is, Process &p) {

    /* read in deadline and required Time, skips leading spaces auto */
    is >> p.deadline;
    is >> p.requiredTime;

    /* skips space before information, and read in whole line */
    is.ignore();
    getline(is, p.information);

    return is;
}
