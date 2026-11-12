/*
 * file: proj1-main.cpp
 * author: Owen Murphy
 * course: CSI 1440
 * assignment project 1
 * due date 1/20/2020
 *
 * date modified: 1/15/2020
 *      - created project
 * date modified: 1/20/2020
 *      - created the main function
 * date modified: 1/21/2020
 *      - did the implementation of the solution driver using the functions
 * date modified: 1/25/2020
 *      - deleted duplicate code and made output easier to read
 */

#include "proj1-person.hpp"
#include <iostream>
#include <fstream>
#include <string>

using namespace std;

const int SIZE_OF_PEOPLE = 25;

int main() {
    // Data Abstraction
    Person people[SIZE_OF_PEOPLE];
    Person *peopleptr[SIZE_OF_PEOPLE];
    int numPeople = 0;
    ifstream inputFile;
    string findPerson;
    Person *foundPerson;

    // User Input
    inputFile.open("students.dat"); // opening the file
    if (!inputFile) {
        cerr << "file not open.\n";
        return 1;
    }
    while (getAPersonFromStream(inputFile, (people + numPeople)) && numPeople < 26) { // Populate with the data
        numPeople++;
    }
    inputFile.close(); // closing the file once all input is read

    // Data Processing & Output
    for (int i = 0; i < numPeople; i++) {
        peopleptr[i] = &people[i]; // assigning each pointer to their respective person array position
    }

    cout << "\nSorting person array by age...\n";
    sortPersonArrayByAge(peopleptr, numPeople); // sort the person pointer array by age

    cout << "\nDisplaying the first 5 persons:\n";
    for (int i = 0; i < 5 && i < numPeople; i++) {
        displayAPerson(cout, peopleptr[i]); // display first 5 persons if they exist
        cout << endl;
    }

    cout << "\nSorting person array by name...\n";
    sortPersonArrayByName(peopleptr, numPeople); // sorting the person array by name

    cout << "\nDisplaying the first 5 persons:\n";
    for (int i = 0; i < 5 && i < numPeople; i++) {
        displayAPerson(cout, peopleptr[i]); // Displaying the first 5 Persons if they exist
        cout << endl;
    }

    // Find and display a Person until "no more" is inputted by the user
    cout << "\nEnter the name of a person to find that person\n";
    getline(cin, findPerson, '\r'); // get the person's name
    cin.ignore(2, '\n');

    while (findPerson != "no more") {
        foundPerson = findAPerson(peopleptr, numPeople, findPerson);
        if (foundPerson != nullptr) { // only display if the person was found else display not found
            cout << foundPerson->name << " is " << foundPerson->age << " years old.\n";
        }
        else {
            cout << "Person not found.\n";
        }
        getline(cin, findPerson, '\r');
        cin.ignore(2, '\n');
    }
    return 0;
}