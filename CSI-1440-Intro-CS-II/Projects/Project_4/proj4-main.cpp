/**
 * file: proj4-main.cpp
 * author: Owen Murphy
 * course: CSI 1440
 * assignment: project 4
 * due date: 02/10/2020
 *
 * date modified:  02/03/2020
 *    - file created
 *
 */

#include <iostream>
#include "proj4-ItemInfo.hpp"
#include <fstream>

using namespace std;

ifstream &getline(ifstream&, char *);
void sortArray(ItemInfo *, int);
ItemInfo *resizeArray(ItemInfo *, int *, int *);
void fillItemObj(ItemInfo *, char *, int);
void printTopFive(ostream&, ItemInfo *, int);

int main () {

    // Data Abstraction
    int size = 0;
    int capacity = 2;
    ItemInfo *listOfItems = new ItemInfo[capacity];
    char buffer[500], eachChar;
    ifstream inputFile;

    // User Input
    inputFile.open("proj4-productServices.csv");

    if (!inputFile) { // Check if file opened
        cerr << "error" << endl;
        return 1;
    }


    // Data Processing && Output
    for (int i = 0; i < 3; i++) { // get garbage
        inputFile.get(eachChar);
    }

    while (getline(inputFile, buffer)) {
        listOfItems = resizeArray(listOfItems, &size, &capacity);
        fillItemObj(listOfItems, buffer, size);
        size++;
    }

    sortArray(listOfItems, size);

    printTopFive(cout, listOfItems, size);

    inputFile.close();
    delete [] listOfItems;
    listOfItems = nullptr;

    return 0;
}

ItemInfo *resizeArray(ItemInfo *items, int *size, int *capacity) {
    if (*size >= *capacity) {
        *capacity += 2;
        ItemInfo *temp = new ItemInfo[*capacity];
        for (int i = 0; i < *size; i++) {
            temp[i] = items[i]; // set each member of the objects
        }
        if (items != nullptr) {
            delete[] items; // FIXME: this is not allowed?
        }

        items = temp;
        temp = nullptr;
    }
    return items;
}

ifstream &getline(ifstream& file, char *buffer){
    char eachChar, *startBuffer = buffer;
    file.get(eachChar);
    while ((eachChar != '\n') && eachChar != '\0') {
        *buffer = eachChar;
        buffer++;
        file.get(eachChar);
    }
    *buffer = '\0';
    return file;
}

void fillItemObj(ItemInfo *item, char *buffer, int size) {
    char eachChar, itemBuffer[500];

    eachChar = *buffer;

    for (int i = 0; i < 4; i++) {
        int index = 0;
        while (eachChar != ',' && eachChar != '\0' && eachChar != '\r') {
            itemBuffer[index] = eachChar;


            buffer++;
            eachChar = *buffer;
            index++;
        }
        buffer++;
        eachChar = *buffer;
        itemBuffer[index] = '\0';
        if (i == 0) {
            item[size].setItemId(itemBuffer);
        }
        else if (i == 1) {
            item[size].setDescription(itemBuffer);
        }
        else if (i == 2) {
            item[size].setManCost(itemBuffer);
        }
        else if (i == 3) {
            item[size].setSellPrice(itemBuffer);
        }
    }
}

void sortArray(ItemInfo *item, int size) {
    for (int i = 0; i < size - 1; i++) {

        for (int j = 0; j < size - 1 - i; j++) {

            if (item[j].calcProfit() < item[j + 1].calcProfit()) {
                ItemInfo temp = item[j];
                item[j] = item[j + 1];
                item[j + 1] = temp;
            }
        }
    }
}

void printTopFive(ostream& out, ItemInfo *items, int size) {

    out << "\"OwenStore\": [" << endl;
    for (int i = 0; i < 5; i++) {
        if (i < size){
            if (i == 0) {
                out << "\t\"firstItem\":{\n";
                items[i].toAmazonJSON(out);
                out << "\t},\n";
            }
            if (i == 1) {
                out << "\t\"secondItem\":{\n";
                items[i].toAmazonJSON(out);
                out << "\t},\n";
            }
            if (i == 2) {
                out << "\t\"thirdItem\":{\n";
                items[i].toAmazonJSON(out);
                out << "\t},\n";
            }
            if (i == 3) {
                out << "\t\"fourthItem\":{\n";
                items[i].toAmazonJSON(out);
                out << "\t},\n";
            }
            if (i == 4) {
                out << "\t\"fifthItem\":{\n";
                items[i].toAmazonJSON(out);
                out << "\t}\n";
            }
        }
    }
    out << "]\n";
}
