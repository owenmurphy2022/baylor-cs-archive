/*
 * file: proj6-testmain.cpp
 * author: Owen Murphy
 * course: CSI 1440
 * assignment: project 6
 * due date: 2/24/2020
 *
 * date modified: 2/20/2020
 *      - Created the file
 * date modified: 2/20/2020
 *      - tested functions
 *
 */

#include <iostream>
#include <fstream>
#include "proj6-BUAthleteList.hpp"
#include "proj6-BUAthlete.hpp"

using namespace std;

int main() {

    cout << "Program Started: " << endl;

    cout << "Testing the BU Athlete class:\n";
    cout << "Setting the following:\n"
         << "\tID = 4524\n"
         << "\tName = Richard Boat\n"
         << "\tSchool = London University\n"
         << "\tEvaluation = 2\n"
         << "\tPosition = OL\n\n";

    BUAthlete athlete;
    POSITION position = OL;
    athlete.setID(4524);
    athlete.setName("Richard Boat");
    athlete.setSchool("London University");
    athlete.setEvaluation(2);
    athlete.setPosition(position);

    cout << athlete.toString() << endl;


    cout << "\n\n\nNow testing the BUAthleteList\n\n";
    BUAthleteList list;
    cout << "Setting 3 BUAthletes\n";
    list.addNCAAAthlete(2213,"Owen Murphy","yes","Oxford Univeristy");
    list.addNCAAAthlete(3215,"William Penn","yes","Cambridge Univeristy");
    list.addNCAAAthlete(1566,"Thomas Edison","no","Harvard University");
    POSITION pos = RB;
    list.setBUInfo(0, pos,9);
    pos = QB;
    list.setBUInfo(1, pos, 10);
    pos = LB;
    list.setBUInfo(2, pos, 7);
    cout << list.toString() << endl;
/*
    cout << "\nusing sorting by Position\n";
    list.sortByPosition();
    cout << list.toString() << endl;
*/
    cout << "\nusing sorting by Evaluation\n";
    list.sortByEvaluation();
    cout << list.toString() << endl;

    cout << "\nUsing sorting by ID\n";
    list.sortById();
    cout << list.toString() << endl;

    cout << "\nTesting the \"BUAthlete& operator[](int ndx)\" by setting a temp variable to first posistion"
         << "after all the sorting\n" << endl;
    BUAthlete temp = list[0];
    string str = temp.toString();
    cout << temp.toString() << endl << "\n\n\n";

    cout << "\nTesting find by Id performing binary search to find iD: 2213\n";
    int index = list.findById(2213);
    cout << "index (should return 1): " << index << endl;
    list[0].getPosition();

    BUAthleteList list1;

    int id;
    string name, loi, school;
    ifstream inputFile("proj6-NCAAAthlete.csv");

    if (!inputFile) {
        cerr << "Error" << endl;
        return 1;
    }

    string idNum; int num = 0;
    char trash;
    inputFile >> trash >> trash >> trash;
    while (getline(inputFile, idNum, ',')) {
        getline(inputFile, name, ',');
        getline(inputFile, loi, ',');
        getline(inputFile, school, '\r');
        inputFile.ignore();

        id = aToI(idNum);
        list1.addNCAAAthlete(id, name, loi, school);
        num++;
    }
    cout << endl << list1.toString() << endl;


    return 0;

}

/*
 *
 */