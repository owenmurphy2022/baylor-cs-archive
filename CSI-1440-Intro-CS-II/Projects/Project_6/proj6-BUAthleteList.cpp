/*
 * file: proj6-BUAthleteList.cpp
 * author: Owen Murphy
 * course: CSI 1440
 * assignment: project 6
 * due date: 2/24/2020
 *
 * date modified: 2/20/2020
 *      - Created the file
 * date modified: 2/20/2020
 *      - Implemented Functions
 *
 */
#include "proj6-BUAthleteList.hpp"
#include "proj6-BUAthlete.hpp"
#include "proj6-NCAAAthlete.hpp"
#include <cstring>
using namespace std;

void BUAthleteList::resizeArray() {
    if (this->size >= this->capacity) { // check the size then resize if need more room
        this->capacity += 2;
        BUAthlete *temp = new BUAthlete[this->capacity];
        for (int i = 0; i < this->size; i++) {
            temp[i] = this->list[i];
        }
        delete [] this->list;
        this->list = temp;
        temp = nullptr;
    }
}

BUAthleteList::BUAthleteList() {
    this->size = 0;
    this->capacity = 2;
    this->list = new BUAthlete[this->capacity];
}

BUAthleteList::BUAthleteList(const BUAthleteList& obj) {
    this->size = obj.size;
    this->capacity = obj.capacity;
    this->list = new BUAthlete[this->capacity];
    for (int i = 0; i < size; i ++) {
        this->list[i] = obj.list[i];
    }
}

BUAthleteList::~BUAthleteList() {
    delete [] this->list;
}

BUAthleteList& BUAthleteList::operator=(const BUAthleteList& obj) {
    if (this != &obj) { // Make sure they are not the same object
        delete [] this->list;

        this->size = obj.size;
        this->capacity = obj.capacity;
        this->list = new BUAthlete[this->capacity];
        for (int i = 0; i < this->size; i++) {
            this->list[i] = obj.list[i];
        }
    }
    return *this;
}

void BUAthleteList::addNCAAAthlete(int ID, string name, string LOI, string school) {
    resizeArray(); // check to make sure it is big enough
    this->list[this->size].setID(ID);
    this->list[this->size].setName(name);
    this->list[this->size].setLOI(LOI);
    this->list[this->size].setSchool(school);

    this->size++;
}

void BUAthleteList::setBUInfo(int index, POSITION pos, int eval) {
    if (index >= 0 && index < this->size) { // make sure it is a valid index
        this->list[index].setPosition(pos);
        this->list[index].setEvaluation(eval);
    }
}

int BUAthleteList::findById(int id) {
    //Performing binary search
    int index = -1; // if not found
    int mid, low, high, found = 1;
    high = this->size - 1;
    low = 0;

    while (high >= low && found) {
        mid = (high + low) / 2;

        if (this->list[mid].getID() > id) {
            high = mid - 1;
        } else if (this->list[mid].getID() < id) {
            low = mid + 1;
        } else {
            index = mid;
            found = 0;
        }
    }
    return index;
}

void BUAthleteList::sortById() {
    string c = "id"; // solely to call on the correct pivots and comparison in the partition and quicksort functions
    Quicksort(this->list, 0, this->size - 1, c);
}

void BUAthleteList::sortByPosition() {
    string c = "position"; // solely to call on the correct pivots and comparison in the partition and quicksort functions
    Quicksort(this->list, 0, this->size - 1, c);
}

void BUAthleteList::sortByEvaluation() {
    // this is sub sort, so using bubble sort
    for (int i = 0; i < this->size - 1; i++) {

        for (int j = 0; j < this->size - 1 - i; j ++) {

            if (this->list[j].getEvaluation() < this->list[j + 1].getEvaluation()) {
                BUAthlete temp = this->list[j];
                this->list[j] = this->list[j + 1];
                this->list[j + 1] = temp;
            }
        }
    }
}

BUAthlete& BUAthleteList::operator[](int ndx) {
    return this->list[ndx];
}

string BUAthleteList::toString() {
    string str, returnString;
    ostringstream outString;
    for (int i = 0; i < this->size; i++) {
        switch (this->list[i].getPosition()) {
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
        outString << "[" << i << "]\n" << "ID: " << this->list[i].getID();
        outString << "\nName: " << this->list[i].getName();
        outString << "\nSchool: " << this->list[i].getSchool();
        outString << "\nEvaluation: " << this->list[i].getEvaluation();
        outString << "\nPosition: " << str;
        outString << "\n";
    }
    returnString = outString.str();
    return  returnString;
}


// Helper functions
int Partition(BUAthlete *list, int i, int k, string c) {
    int l, h, midpoint, pivot;
    bool done;

    midpoint = i + (k - i) / 2;
    if (c == "id") {
        pivot = list[midpoint].getID();
    }
    else {
        pivot = list[midpoint].getPosition();
    }
    done = false;
    l = i;
    h = k;

    while (!done) {

        // Increment l while list[l].getId() < pivot
        if (c == "id") {
            while (list[l].getID() < pivot) {
                ++l;
            }

            // Decrement h while pivot < list[h].getId()
            while (list[h].getID() > pivot) {
                --h;
            }
        }
        else {
            while (list[l].getPosition() < pivot) {
                ++l;
            }

            while (list[h].getPosition() > pivot) {
                --h;
            }
        }

        /* If there are zero or one elements remaining, all number are partitioned. Return h */
        if (l >= h) {
            done = true;
        }
        else {
            // Swap list[l].getId() and numbers[h].getId()
            BUAthlete temp = list[l];
            list[l] = list[h];
            list[h] = temp;

            ++l;
            --h;
        }
    }

    return h;
}

void Quicksort(BUAthlete *list, int i, int k, string c) {
    int j;
    // Base case: If there are 1 or zero elements to sort, partition is already sorted
    if (i >= k) {
        return;
    }

    /* Partition the data within the array of BUAthletes . Value j returned from partitioning is
     * location of last element in low partition. */
    j = Partition(list, i, k, c);

    // Recursively sort low partition (i to j) and high partition (j + 1 to k)
    Quicksort(list, i, j, c);
    Quicksort(list, j + 1, k, c);
}

int aToI(string c) {
    // converting from the ascii value to integer
    stringstream ss(c);
    int integer;

    ss >> integer;
    return integer;
}

POSITION stringToPositionEnum(string pos) {
    // This is for the purpose of comparing the position to convert to correct enumerated position index
    string position[] = {"OL", "QB", "RB", "WR", "TE", "DL", "DE", "LB", "CB", "S", "K", "NA"};
    int posNum = 1;
    POSITION playerPos = OL;

    // Find what index the position is in the enumeration
    for (int i = 0; position[i] != "NA"; i++) {
        if (pos == position[i]) {
            posNum = i;
        }
    }
    // then set the return value to whatever the value is in the index
    switch (posNum) {
        case 0: playerPos = OL; break;
        case 1: playerPos = QB; break;
        case 2: playerPos = RB; break;
        case 3: playerPos = WR; break;
        case 4: playerPos = TE; break;
        case 5: playerPos = DL; break;
        case 6: playerPos = DE; break;
        case 7: playerPos = LB; break;
        case 8: playerPos = CB; break;
        case 9: playerPos = S; break;
        case 10: playerPos = K; break;
        default: break;
    }
    return playerPos;
}