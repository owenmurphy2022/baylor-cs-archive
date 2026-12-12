

#include <iostream>
#include <string> // string getline()
#include <fstream> // ifstream ofstream


using namespace std;

const int PLIST_SIZE = 10;

void readPerson(istream &in, string &name, int &age) {
    getline(in, name);
    in >> age;
    in.ignore(3, '\n');
}
void requestInfo(ostream &out, string msg) {
    out << msg << endl;
}

void writePerson( ostream &out, string name, int age) {
    out << name << endl;
    out << age << endl;

}

string readAgain(ostream &out, istream &in) {
    string choice;

    out << "Do you want to read in another person (yes/no)? " << endl;
    in >> choice;
    in.ignore(3, '\n');

    return choice;
}

int findPerson(string pNames[], string name) {
    /* Setting pos to -1 to indicate the person was not found */
    int pos = -1, index = 0;

    /* Search for the name in the array, if it is found then set index and exit loop */
    while ((pos == -1) && (index < PLIST_SIZE)) {
        if (pNames[index] == name) {
            pos = index;
        }
        index++;
    }

    return pos;
}

int main() {

    // Data Abstraction
    string name, choice, pTypeChoice;
    int age;
    bool fileRead = false;
    ifstream ipfile;
    ofstream opfile;
    string personNames[PLIST_SIZE]; // using to implement modular version of oop
    int personAges[PLIST_SIZE]; // using to implement modular version of oop
    double customerShipRate[PLIST_SIZE] = {5.0};
    string customerNames[PLIST_SIZE]; // modular version of the inherited data member
    int customerAges[PLIST_SIZE]; // modular version of the inherited data member
    int index = 0; // keep track of the index

    /* Asking the user if they would like to read in name and ages from an input file */
    cout << "Would you like to read the data from a file? " << endl;
    cin >> choice;
    cin.ignore(3, '\n');

    /* open the file if the person would like to read from the input file, also check if it opened correctly */
    if (choice == "yes") {
        fileRead = true;
        ipfile.open("iperson.txt");
        if (!ipfile) {
            cerr << "Can't open person.txt for read." << endl;
            return -1;
        }
        ipfile >> pTypeChoice;
        ipfile.ignore(3, '\n');
    } else {
        cout << "What type of Person? (person/customer)" << endl;
        cin >> pTypeChoice;
        cin.ignore(3, '\n');
    }

    if (pTypeChoice == "person") {
        opfile.open("operson.txt");

        /* setting back to default to read first person from keyboard */
        choice = "yes";

        /* Read from file if the person wanted to read from the file */
        if (fileRead) {
            readPerson(ipfile, name, age);
            personNames[index] = name;
            personAges[index] = age;
            if (!ipfile) {
                choice = "no";
            }
        }

        /* Start asking the user for their name and age
         * Also need to keep track of reading and writing names making sure it has not surpassed the capacity */
        while (choice != "no" && index < PLIST_SIZE) {

            /* if not reading from the input file then request from the user name and age */
            if (!fileRead) {
                requestInfo(cout, "Please enter your name followed by your age.");
                readPerson(cin, name, age);
                personNames[index] = name;
                personAges[index] = age;
            }

            /* Writing to an output file the name and age whether that be from use or the input file */
            writePerson(opfile, personNames[index], personAges[index]);


            /* After getting the preceding name and age from user, ask if the person would like to input more names
             * If the person was wanting to read from the file in the first place then get information from the file,
               and if the file is empty set choice to no and exit the loop
             * incrementing index after a full read and write has happened */
            index++;
            if (!fileRead) {
                choice = readAgain(cout, cin);
            } else {
                readPerson(ipfile, name, age);
                personNames[index] = name;
                personAges[index] = age;
                if (!ipfile) {
                    choice = "no";
                }
            }
        }

        /* Only close the file if the user wanted to open it and it was already open */
        if (fileRead) {
            ipfile.close();
        }
        opfile.close();

        cout << "Which person are you looking for? " << endl;
        getline(cin, choice);

        /* Call findPerson to find the person, if it is found at index greater than -1 then print the name
           and age to the screen. Else, print that it was not found */
        if ((index = findPerson(personNames, choice)) != -1) {
            cout << "Found your person: " << endl;
            writePerson(cout, personNames[index], personAges[index]);
        } else {
            cout << "Couldn't find your person: " << choice << endl;
        }
    } else {
        /* open the file for the customer */
        opfile.open("ocustomer.txt");
        choice = "yes";

        /* if user wants to read from the file then read in the name, age, and shipping rate and set to
           the memory allocated for them
         * check to see if file has more info, if it does not then set choice to no so loop does not execute */
        if (fileRead) {
            readPerson(ipfile, name, age);
            customerNames[index] = name;
            customerAges[index] = age;
            ipfile >> customerShipRate[index];
            ipfile.ignore(3, '\n');
            if (!ipfile) {
                choice = "no";
            }
        }

        /* while index has not reached capacity and use wants to keep inputting from or keyboard starting getting more
           names, ages, and shipping rates */
        while (choice != "no" && index < PLIST_SIZE) {

            /* If user is input from keyboard then request customer information and set the memory to what the use
               entered */
            if (!fileRead) {
                requestInfo(cout, "Please enter your name followed by your age then shipping rate");
                readPerson(cin, name, age);
                customerNames[index] = name;
                customerAges[index] = age;
                cin >> customerShipRate[index];
                cin.ignore(3, '\n');
            }

            /* write the customer information to the file */
            writePerson(opfile, customerNames[index], customerAges[index]);
            opfile << customerShipRate[index] << endl;

            /* incrementing index after read and write is fully processed */
            index++;

            /* If user is inputing information for customer from keyboard then ask if they want to input more
               else the use was inputing information from the input file so read from that and set the information
               to the respective memory allocatd for it */

            if (!fileRead) {
                choice = readAgain(cout, cin);
            } else {
                readPerson(ipfile, name, age);
                customerNames[index] = name;
                customerAges[index] = age;
                ipfile >> customerShipRate[index];
                ipfile.ignore(3, '\n');

                /* If file has no data left, set choice equal to no and exit loop */
                if (!ipfile) {
                    choice = "no";
                }
            }
        }
        /* Only close file it it was by user and correctly */
        if (fileRead) {
            ipfile.close();
        }

        opfile.close();

        cout << "Which person are you looking for? " << endl;
        getline(cin, choice);

        /* if the name is not -1, i.e. found, then print info to screen, else print not found */
        if ( (index = findPerson(customerNames, choice)) != -1) {
            cout << "Found your person: " << endl;
            writePerson(cout, customerNames[index], customerAges[index]);
            cout << customerShipRate[index] << endl;
        } else {
            cout << "Couldn't find your person: " << choice << endl;
        }
    }

    return 0;
}