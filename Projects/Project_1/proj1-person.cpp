/*
 * file: proj1-person.cpp
 * author: Owen Murphy
 * course: CSI 1440
 * assignment project 1
 * due date 1/20/2020
 *
 * date modified: 1/15/2020
 *      - created project
 * date modified: 1/20/2020
 *      - Implemented functions
 * date modified: 1/21/2020
 *      - Revised and make the function work
 */

#include "proj1-person.hpp"
#include <sstream>


istream &getAPersonFromStream(istream & in, Person *person) {
    string str, str1;
    istringstream streamVar;

    getline(in, person->name, ',');
    getline(in, str1);

    streamVar.str(str1);
    streamVar >> person->age;

    return in;
}

void sortPersonArrayByAge(Person **persons, int size) {
    int i, j, indexSmallest;

    for (i = 0; i < size - 1; i++) {

        // Find index of smallest remaining element
        indexSmallest = i;
        for (j = i + 1; j < size; j++) {

            if (persons[j]->age < persons[indexSmallest]->age) {
                indexSmallest = j;
            }
        }

        swap(persons[i], persons[indexSmallest]);
        }
}


void sortPersonArrayByName(Person **persons, int size) {

    for (int pass = 0; pass < size - 1; pass++) {

        for (int i = 0; i < size - 1 - pass; i++) {

            if (persons[i]->name > persons[i + 1]->name) {

                // Swap the values
                swap(persons[i], persons[i + 1]);
            }
        }
    }
}

Person *findAPerson(Person **persons, int size, string name) {
    Person *person = nullptr;
    bool found = false;

    for (int i = 0; i < size && !found; i++) {
        if (persons[i]->name == name) {
            person = persons[i];
            found = true;

        }
    }

    return person;
}

void displayAPerson(ostream &os, const Person *person) {
    os << (*person).name << " is " << (*person).age << " years old.";
}