/**
 * file: Driver.cpp
 * author: Owen Murphy
 * course: CSI 1440
 * assignment: Lab 6
 * due date: 03/30/2020
 *
 * date modified: 03/25/2020
 *      - file created
 *
 * date modified: 03/26/2020
 *      - class instantiated
 */

#include "IntArray.h"
#include <iostream>
#include <fstream> // fstream
#include <ctime> // time()

using namespace std;

const int N = 10;

int main () {

    // Data Abstraction
    IntArray myInt;
    fstream file;
    int x, n = 0;

    file.open("intArray.bin", ios::binary | ios::out | ios::in);

    // Testing bubbleSort
    myInt.readObject(file);
    cout << "Starting bubbleSort..." << endl;
    time_t start = time(NULL);
    myInt.bubbleSort();
    time_t stop = time(NULL);
    cout << "bubbleSort Done..." << endl;
    cout << "time: " << stop - start << endl;

    // Testing quickSort
    myInt.readObject(file);
    cout << "Starting quickSort..." << endl;
    start = time(NULL);
    myInt.quickSort();
    stop = time(NULL);
    cout << "quickSort Done..." << endl;
    cout << "time: " << stop - start << endl;

    file.close();

    return 0;
}