/*
 * file: proj6-main.cpp
 * author: Owen Murphy
 * course: CSI 1440
 * assignment: project 6
 * due date: 2/24/2020
 *
 * date modified: 2/20/2020
 *      - Created the file
 * date modified: 03/01/2020
 *      - Implemented the project
 *
 */
#include <iostream>
#include <sstream>
#include <fstream>
#include "proj6-NCAAAthlete.hpp"
#include "proj6-BUAthlete.hpp"
#include "proj6-BUAthleteList.hpp"

using namespace std;


int main() {

    // Data Abstraction
    BUAthleteList athletes;
    ifstream inputFileNCAA("proj6-NCAAAthlete.csv");
    ifstream inputFileAranda("proj6-BUAthlete.csv");
    string name, loi, school, idNum, pos, eval;
    BUAthlete BUplayer;


    // User Input
    if (!inputFileNCAA) { // check to make sure the file is opened
        cerr << "File not open." << endl;
        exit(0);
    }

    if (!inputFileAranda) {
        cerr << "File not open." << endl;
        // check to make sure it was read in.
    }

    // get abitrary trash at beginning of file
    inputFileNCAA.ignore(3);

    // Read in from the NCAA file
    while (getline(inputFileNCAA, idNum, ',')) {
        getline(inputFileNCAA, name, ',');
        getline(inputFileNCAA, loi, ',');
        getline(inputFileNCAA, school, '\r'); // get rid of the \r\n. This is a problem
        inputFileNCAA.ignore(); // skip the'\n' after the '\r'

        int id = aToI(idNum); // convert to an integer data type
        athletes.addNCAAAthlete(id, name, loi, school); // add the athlete to records
    }
    inputFileNCAA.close(); // done with the file

    // Processing && Output
    athletes.sortById(); // need to order by id in order to perform binary search

    inputFileAranda.ignore(3);
    while (getline(inputFileAranda, idNum, ',')) {
        getline(inputFileAranda, pos, ',');
        getline(inputFileAranda, eval, '\r');
        inputFileAranda.ignore();

        int id = aToI(idNum); // convert to integer
        int evalNum = aToI(eval); // convert to integer

        POSITION playerPos = stringToPositionEnum(pos);

        BUplayer.setEvaluation(evalNum);
        BUplayer.setID(id);
        BUplayer.setPosition(playerPos);

        int index = athletes.findById(BUplayer.getID());
        athletes.setBUInfo(index, BUplayer.getPosition(), BUplayer.getEvaluation());
    }
    inputFileAranda.close();
    //cout << endl << athletes.toString() << endl;
    athletes.sortByPosition(); // sort by enumerated athlete Position
    athletes.sortByEvaluation(); // subsort by evaluation



    // Printing out the top 2 players of each position

    cout << "Printing the top 2 athletes of each position:\n\n";

    int posArray[] = {0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10};
    for (int i : posArray) {
        int count = 0;
        for (int j = 0; j < 20 && count < 2; j++) {

            if (athletes[j].getPosition() == i) {
                cout << athletes[j].toString() << endl;
                count++;
            }
        }
    }

    return 0;
}
