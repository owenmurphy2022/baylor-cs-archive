#include <iostream>
#include <string> // string getline()
#include <fstream> // ifstream ofstream

using namespace std;

const int PLIST_SIZE = 10;

class Person {
private:
    string name;
    int age;
public:
    string getName() {return name; }
    void readPerson( istream & );
    void writePerson (ostream & );
};

void Person::readPerson(istream &in) {
    getline(in, name);
    in >> age;
    in.ignore(3, '\n');
}

void Person::writePerson(ostream &out) {
    out << name << endl;
    out << age << endl;
}

void requestInfo(ostream &out, string msg) {
    out << msg << endl;
}

string readAgain( ostream &out, istream &in) {
    string choice;

    out << "Do you want to read in another person (yes/no)? " << endl;
    in >> choice;
    in.ignore(3, '\n');

    return choice;
}

class Customer {
private:
    string name;
    int age;
    double shippingRate;
public:
    Customer();
    string getName();
    double getShippingRate();
    void readPerson(istream &);
    void writePerson( ostream &);
};

Customer::Customer() {
    shippingRate = 5.0;
}

string Customer::getName() {
    return name;
}

double Customer::getShippingRate() {
    return shippingRate;
}

void Customer::readPerson(istream & in) {
    getline(in, name);
    in >> age;
    in >> shippingRate;
    in.ignore(3, '\n');
}

void Customer::writePerson(ostream &out) {
    out << name << endl;
    out << age << endl;
    out << shippingRate << endl;
}

class MegaCustomer {
private:
    string name;
    int age;
    double shippingRate;
public:
    MegaCustomer();
    string getName();
    void readPerson(istream &);
    void writePerson(ostream &);
    double getShippingRate();
};

MegaCustomer::MegaCustomer() {
    shippingRate = 0;
}

string MegaCustomer::getName() {
    return name;
}

double MegaCustomer::getShippingRate() {
    return shippingRate;
}

void MegaCustomer::readPerson(istream &in) {
    getline(in, name);
    in >> age;
    in.ignore(3, '\n');
}

void MegaCustomer::writePerson(ostream &out) {
    out << name << endl;
    out << age << endl;
}

int findPerson (Customer cList[], string name) {
    int pos = -1, index = 0;

    while (pos == -1 && index < PLIST_SIZE) {
        if ( cList[index].getName() == name) {
            pos = index;
        }
        index++;
    }

    return pos;
}

int findPerson (MegaCustomer mList[], string name) {
    int pos = -1, index = 0;

    while (pos == -1 && index < PLIST_SIZE) {
        if ( mList[index].getName() == name) {
            pos = index;
        }
        index++;
    }

    return pos;
}

int findPerson(Person pList[], string name) {
    int pos = -1, index = 0;

    while (pos == -1 && index < PLIST_SIZE) {
        if ( pList[index].getName() == name) {
            pos = index;
        }
        index++;
    }

    return pos;
}

int main() {

    Person pList[PLIST_SIZE];
    Customer cList[PLIST_SIZE];
    MegaCustomer mList[PLIST_SIZE];
    string choice, pTypeChoice, msg = "Please enter your name followed by your age.";
    int index = 0;
    bool fileRead = false;
    ifstream ipFile;
    ofstream opFile;

    cout << "Would you like to read the data from a file (yes/no)? " << endl;
    cin >> choice;
    cin.ignore(3, '\n');

    if (choice == "yes") {
        fileRead = true;
        ipFile.open("iperson.txt");
        if (!ipFile) {
            cerr << "Can't open person.txt for read." << endl;
            return -1;
        }
        ipFile >> pTypeChoice;
        ipFile.ignore(3, '\n');
    } else {
        cout << "What type of Person? (person/customer/mega)" << endl;
        cin >> pTypeChoice;
        cin.ignore(3, '\n');
    }

    if (pTypeChoice == "person") {
        opFile.open("operson.txt");

        /* setting back to default to read first person from keyboard */
        choice = "yes";

        /* Read from the file if the person wanted to read from the file */
        if (fileRead) {
            pList[index].readPerson(ipFile);
            if (!ipFile) {
                choice = "no";
            }
        }

        /* Start asking the user for their name and age
         * Also need to keep track of reading and writing names making sure it has not surpassed the capacity */
        while (choice != "no" && index < PLIST_SIZE) {

            /* If not reading from the file then request from the user name and age*/
            if (!fileRead) {
                requestInfo(cout, msg);
                pList[index].readPerson(cin);
            }

            /* Writing to an output file the name and age whether that be from the user or the input file*/
            pList[index].writePerson(opFile);

            /* After getting the preceding name and age from user, ask if the person would like to input more names
            * If the person was wanting to read from the file in the first place then get information from the file,
              and if the file is empty set choice to no and exit the loop
            * incrementing index after a full read and write has happened */
            index++;
            if (!fileRead) {
                choice = readAgain(cout, cin);
            } else {
                pList[index].readPerson(ipFile);
                if (!ipFile) {
                    choice = "no";
                }
            }
        }

        /* Only close the file if the user wanted to open it and it was already open */
        if (fileRead) {
            ipFile.close();
        }
        opFile.close();

        cout << "Which person are you looking for? " << endl;
        getline(cin, choice);

        /* Call findPerson to find the person, if it is found at index greater than -1 then print the name
           and age to the screen. Else, print that it was not found */
        if ((index = findPerson(pList, choice)) != -1) {
            cout << "Found your person: " << endl;
            pList[index].writePerson(cout);
        } else {
            cout << "Couldn't find your person: " << choice << endl;
        }
    }

    /* This is for the customer */
    else if (pTypeChoice == "customer") {
        /* Amend the message to include shipping rate */
        msg = "Please enter your name followed by your age then shipping rate";

        /* open the file for the customer */
        opFile.open("ocustomer.txt");
        choice = "yes";

        /* if user wants to read from the file then read in the name, age, and shipping rate and set to
           the memory allocated for them
         * check to see if file has more info, if it does not then set choice to no so loop does not execute */
        if (fileRead) {
            cList[index].readPerson(ipFile);
            if (!ipFile) {
                choice = "no";
            }
        }

        /* while index has not reached capacity and use wants to keep inputting from or keyboard starting getting more
           names, ages, and shipping rates */
        while (choice != "no" && index < PLIST_SIZE) {

            /* If user is input from keyboard then request customer information and set the memory to what the use
               entered */
            if (!fileRead) {
                requestInfo(cout, msg);
                cList[index].readPerson(cin);
            }

            /* write the customer information to the file */
            cList[index].writePerson(opFile);

            /* incrementing index after read and write is fully processed */
            index++;

            /* If user inputs information for customer from keyboard then ask if they want to input more
               else the use was inputs information from the input file so read from that and set the information
               to the respective memory allocated for it */
            if (!fileRead) {
                choice = readAgain(cout, cin);
            } else {
                cList[index].readPerson(ipFile);

                /* If file has no data left, set choice equal to no to exit loop */
                if (!ipFile) {
                    choice = "no";
                }
            }
        }
        /* Only close file it it was by user and correctly */
        if (fileRead) {
            ipFile.close();
        }

        opFile.close();

        cout << "Which person are you looking for? " << endl;
        getline(cin, choice);

        /* if the name is not -1, i.e. found, then print info to screen, else print not found */
        if ((index = findPerson(cList, choice)) != -1) {
            cout << "Found your person: " << endl;
            cList[index].writePerson(cout);
        } else {
            cout << "Couldn't find your person: " << choice << endl;
        }
    }


    /* This is for the Mega Customer */
    else {

        /* Open the file for the customer */
        opFile.open("mcustomer.txt");
        choice = "yes";

        /* If user wants to read from file then read in name and age and set to memroy alloacted for them
         * Check to see if file has more info, if it does not then set choice to no to exit loop */
        if (fileRead) {
            mList[index].readPerson(ipFile);
            if (!ipFile) {
                choice = "no";
            }
        }

        /* While index has not reached capacity and user still wants to add people continue adding names and ages */
        while (choice != "no" && index < PLIST_SIZE) {

            /* If input is from keyboard then request name and age and set to memory allocated for it */
            if (!fileRead) {
                requestInfo(cout, msg);
                mList[index].readPerson(cin);
            }

            /* Write the mega custmoer info to file */
            mList[index].writePerson(opFile);

            /* Increment index after read and write process */
            index++;

            /* If user inputs name and age from keyboard then ask if they want to continue adding, else info is from
               the file so continue reading from file and set info to mList object */

            if (!fileRead) {
                choice = readAgain(cout, cin);
            } else {
                mList[index].readPerson(ipFile);

                /* If file is empty, set choice to no to exit loop */
                if (!ipFile) {
                    choice = "no";
                }
            }
        }
        /* Only close file if it was opened correctly by user */
        if (fileRead) {
            ipFile.close();
        }

        opFile.close();

        cout << "Which person are you looking for? " << endl;
        getline(cin, choice);

        /* If the name is not -1, i.e. found, then print info to screen, else print not found */
        if ((index = findPerson(mList, choice)) != -1) {
            cout << "Found your person: " << endl;
            mList[index].writePerson(cout);
        } else {
            cout << "Couldn't find your person: " << choice << endl;
        }
    }



    return 0;
}