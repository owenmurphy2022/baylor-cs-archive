/*
 * file: proj6-BUAthlete.cpp
 * author: Owen Murphy
 * course: CSI 1440
 * assignment: project 6
 * due date: 2/24/2020
 *
 * date modified: 2/20/2020
 *      - Created the file
 * date modified: 2/20/2020
 *      - implemented the functions
 *
 */


#include "proj6-BUAthlete.hpp"

// Class member function implementation
void BUAthlete::setEvaluation(int a) {
    this->evaluation = a;
}

void BUAthlete::setPosition(POSITION p) {
    this->bestFit = p;
}

int BUAthlete::getEvaluation() {
    return this->evaluation;
}

POSITION BUAthlete::getPosition() {
    return this->bestFit;
}

string BUAthlete::toString() {
    string str;
    ostringstream outString;
    switch(bestFit) {
        case 0: str = "OL"; break;
        case 1: str = "QB"; break;
        case 2: str = "RB"; break;
        case 3: str = "WR"; break;
        case 4: str = "TE"; break;
        case 5: str = "DL"; break;
        case 6: str = "DE"; break;
        case 7: str = "LB"; break;
        case 8: str = "CB"; break;
        case 9: str = "S";  break;
        case 10: str = "K"; break;
    }
    outString << "ID: " << this->getID() << "\nName: " << this->getName()
              << "\nSchool: " << this->getSchool() << "\nEvaluation: " << this->getEvaluation()
              << "\nPosition: " << str << "\n";
    return  outString.str();
}

// Helper function implementation
