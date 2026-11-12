/*
 * file: proj1-testmain.cpp
 * author: Owen Murphy
 * course: CSI 1440
 * assignment project 1
 * due date 1/27/2020
 *
 * date modified: 1/15/2020
 *      - created project
 * date modified: 1/21/2020
 *      - Tested the functions
 * date modified: 1/25/2020
 *      - made better tests for my function
 */

#include "proj1-person.hpp"
#include <fstream>

using namespace std;

const int PERSON_SIZE = 25;

int main() {

    // Data Abstraction
    Person persons[PERSON_SIZE];
    Person *personptr[PERSON_SIZE];
    ifstream inputFile;
    Person *foundPerson;

    inputFile.open("students.dat"); // open file name "students.dat"

    if (!inputFile) {
        cerr << "file not open.\n";
        return 1;
    }

    cout << "\ntesting the read in from input stream function.\n";
    int location = 0;
    while (getAPersonFromStream(inputFile, (persons + location))) {
        cout << location + 1 << " - ";
        displayAPerson(cout, (persons + location));
        cout << endl;

        location++;
    }
    cout << "Total: " << location << endl;

    // assigning a pointer to each Person in the array
    cout << "\nTesting if assigning person pointer to the array of person objects is working\n";
    for (int i = 0; i < location; i++) {
        personptr[i] = &persons[i];
        cout << "Pointer to person " << i << " - " << personptr[i]->name << " is " << personptr[i]->age;
        cout << " years old.\n";
    }


    cout << "\nTesting \"Sort by Name\" algorithm \n";   // testing sort array of Persons of type object by age
    sortPersonArrayByName(personptr, location);
    for (int i = 0; i < location; i++) {
        displayAPerson(cout, personptr[i]);
        cout << endl;
    }

    cout << "\nTesting \"Sort by Age\" algorithm\n";     // testing sort array of Person of type object by age
    sortPersonArrayByAge(personptr, location);
    for (int i = 0; i < location; i++) {
        displayAPerson(cout, personptr[i]);
        cout << endl;
    }

    cout << "\nTesting \"findAPerson\" function: \n"; // Testing the find a person function
    cout << "Finding Lucy Stephens (front of list):\n";
    foundPerson = findAPerson(personptr, location, "Lucy Stephens");
    if (foundPerson != nullptr) {
        cout << "Expecting \"Lucy Stephens, 18\" - got: " << foundPerson->name << ", " << foundPerson->age << endl;
    }
    else {
        cout << "no name exists\n";
    }

    cout << "\nFinding Jenna Harrison (back of list):\n";
    foundPerson = findAPerson(personptr, location, "Jenna Harrison");
    if (foundPerson != nullptr) {
        cout << "Expecting \"Jenna Harrison, 101\" - got: " << foundPerson->name << ", " << foundPerson->age << endl;
    }
    else {
        cout << "no name exists\n";
    }


    cout << "\nFinding Meghan Lynn Padilla (middle of list):\n";
    foundPerson = findAPerson(personptr, location, "Meghan Lynn Padilla");
    if (foundPerson != nullptr) {
        cout << "Expecting \"Meghan Lynn Padilla, 20\" - got: " << foundPerson->name << ", " << foundPerson->age << endl;
    }
    else {
        cout << "no name exists\n";
    }

    cout << "\nFinding Owen Murphy (not in the list):\n";
    foundPerson = findAPerson(personptr, location, "Owen Murphy");
    if (foundPerson != nullptr) {
        cout << foundPerson->name << ", " << foundPerson->age << endl;
    }
    else {
        cout << "no name exists\n";
    }



    inputFile.close();

    return 0;
}
