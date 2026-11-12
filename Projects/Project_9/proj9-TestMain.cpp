/*
 * TEST FILE
 */


#include <iostream>
#include "proj9-MyVector.h"
#include <iomanip> // setw, setfill

using namespace std;

/**
 * badIndex
 *
 * functions prints Bad Index
 *
 * parameters:
 *      out: send message to out stream
 *
 * Output:
 *      return: nothing
 *      reference parameters: ouput stream to send message
 *      stream: ostream to print message to console
 */
void badIndex(ostream &);

int main() {

    int x;
    cout << "Test Main started\n\n";

    MyVector<int> vector;

    cout << "Testing all functions that throw BADINDEX with empty vector\n";
    cout << "popBack\n\t";
    try {
        vector.popBack(x);
    } catch (BADINDEX) {
        badIndex(cout);
    }

    try {
        cout << "popFront\n\t";
        vector.popFront(x);
    } catch (BADINDEX) {
        badIndex(cout);
    }

    try {
        cout << "front: ";
        cout << vector.front() << endl;
    } catch (BADINDEX) {
        badIndex(cout);
    }

    try {
        cout << "back: ";
        cout << vector.back() << endl;
    } catch (BADINDEX) {
        badIndex(cout);
    }

    try {
        cout << "operator[4]: ";
        cout << vector[4] << endl;
    } catch (BADINDEX) {
        badIndex(cout);
    }

    cout << "\n\nTesting pushFront with 3, 4, 5 in that order\n";
    for (int i = 3; i < 6; i++) {
        vector.pushFront(i);
    }
    cout << "\n--------------------------\n";
    cout << "Current elements: ";
    for (int i = 0; i < vector.getSize(); i++ ) {
        cout << vector[i] << " ";
    }
    cout << "\n--------------------------\n";
    cout << "Front(): " << vector.front() << "\nback(): " << vector.back() << endl;

    cout << "Testing copy contructor...\n";
    MyVector<int> vector1(vector);

    cout << "Testing operator=()..\n";
    MyVector<int> vector2;
    vector2 = vector1;

    cout << "\n\nTesting pushBack with 8\n";
    vector.pushBack(8);

    cout << "\n--------------------------\n";
    cout << "Current elements: ";
    for (int i = 0; i < vector.getSize(); i++ ) {
        cout << vector[i] << " ";
    }
    cout << "\n--------------------------\n";

    cout << "last element: " << vector.back();

    cout << "\n\nTesting popFront and popBack\n";

    vector.popFront(x);
    cout << "Front popped: " << x << endl;

    vector.popBack(x);
    cout << "Back popped: " << x << endl;

    cout << "\n--------------------------\n";
    cout << "Current elements: ";
    for (int i = 0; i < vector.getSize(); i++ ) {
        cout << vector[i] << " ";
    }
    cout << "\n--------------------------\n";

    cout << "size: " << vector.getSize();

    cout << "\nempty: " << vector.isEmpty();

    cout << "\n\nNow testing erase()\n";
    vector.erase();

    try {
        cout << "\nfront: ";
        cout << vector.front();
    } catch (BADINDEX) {
        badIndex(cout);
    }

    try {
        cout << "back: ";
        cout << vector.back();
    } catch (BADINDEX) {
        badIndex(cout);
    }

    cout << "\n\nTest Main ended\n";
    return 0;
}


void badIndex(ostream &out) {
    out << "Bad Index\n";
}