/*
 * file: proj7-sequentialMain3.cpp
 * author: Owen Murphy
 * course: CSI 1440
 * assignment: project 7
 * due date: 03/16/2020
 *
 * date modified: 03/07/2020
 *      - Created the file
 *      - implemented the sequential program of putting into a file all the names
 */

#include <iostream>
#include <string> // string getline()
#include <fstream> // ifstream ofstream

using namespace std;

int main() {

    string name, choice;
    int age;
    bool fileRead = false;
    ifstream ipfile;
    ofstream opfile;

    cout << "Would you like to read the data from a file? " << endl;
    cin >> choice;
    cin.ignore(3, '\n');

    if (choice == "yes") {
        fileRead = true;
        ipfile.open("iperson.txt");
        if (!ipfile) {
            cerr << "Can't open person.txt for read." << endl;
            return -1;
        }
    }

    opfile.open("operson.txt");

    choice = "yes";

    if (fileRead) {
        getline(ipfile, name);
        ipfile >> age;
        ipfile.ignore(3, '\n');
        if (!ipfile) {
            choice = "no";
        }
    }

    while (choice != "no") {
        if (!fileRead) {
            cout << "Please enter your name followed by your age." << endl;
            getline(cin, name);
            cin >> age;
            cin.ignore(3, '\n');
        }

        opfile << name << endl;
        opfile << age << endl;

        if (!fileRead) {
            cout << "Do you want to read in another person (yes/no)? " << endl;
            cin >> choice;
            cin.ignore(3, '\n');
        } else {
            getline(ipfile, name);
            ipfile >> age;
            ipfile.ignore(3, '\n');
            if (!ipfile) {
                choice = "no";
            }
        }
    }
    if (fileRead) {
        ipfile.close();
    }

    opfile.close();
    return 0;
}