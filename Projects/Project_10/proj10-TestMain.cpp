/**
 * file: proj7-proj7-TestMain.cpp
 * author: Owen Murphy
 * course: CSI 1440
 * assignment: project 10
 * due date: 04/27/2020
 *
 * date modified: 04/18/2020
 *      - file created
 *      - tested functions, default, copy, destructor
 * date modified: 04/19/2020
 *      - tested functions, pushFront, destructor, overloaded assignment
 *        operator
 */

#include <iostream>
#include "proj10-List.h"

using namespace std;

/**
 * errorMessage
 *
 * function prints an error message to screen if function access bad index
 *
 * parameters:
 *      &out: stores output on output buffer
 *
 * output:
 *      return: nothing
 *      reference parameters: &out stores characters on buffer
 *      stream: &out stores characters on buffer
 */
void errorMessage(ostream &);

int main() {

    List<int> a;
    int x;

    cout << "ATTENTION:\n\tThe isEmpty() is already testing when the functions"
         << " are called.\n\n";

    cout << "Testing all functions that throw BADINDEX with empty list\n\n";
    try {
        cout << "popFront(): ";
        a.popFront(x);

    } catch (BADINDEX) {
        errorMessage(cout);
    }

    try {
        cout << "popBack(): ";
        a.popBack(x);

    } catch (BADINDEX) {
        errorMessage(cout);
    }

    try {
        cout << "front(): ";
        a.front();

    } catch (BADINDEX) {
        errorMessage(cout);
    }

    try {
        cout << "back(): ";
        a.back();

    } catch (BADINDEX) {
        errorMessage(cout);
    }

    try {
        cout << "operator[4]: ";
        cout << a[4] << endl;

    } catch (BADINDEX) {
        errorMessage(cout);
    }

    cout << "\n\nTesting pushBack with 6, 7, 8, 9, 10 in that order...\n\n";
    for (int i = 6; i <= 10; i++) {
        a.pushBack(i);
    }

    try {
        cout << "front(): " << a.front() << endl;
    } catch (BADINDEX) {
        errorMessage(cout);
    }

    cout << "testing operator[]\n";
    cout << "---------------------------\n";

    for (int i = 1; i <= 5; i++ ) {
        try {
            cout << a[i] << " ";
        } catch (BADINDEX) {
            errorMessage(cout);
        }
    }
    cout << "\n---------------------------\n\n";

    cout << "Testing pushFront with 5, 4, 3, 2, 1 in that order...\n\n";
    for (int i = 5; i > 0; i--) {
        a.pushFront(i);
    }

    cout << "---------------------------\nContents of object named \"a\":\n";
    for (int i = 1; i <= 10; i++ ) {
        try {
            cout << a[i] << " ";
        } catch (BADINDEX) {
            errorMessage(cout);
        }
    }
    cout << "\n---------------------------\n\n";

    cout << "Testing copy constructor and naming object b...\n\n";
    List<int>b = a;

    cout << "---------------------------\nContents of b:\n";
    for (int i = 1; i <= 10; i++ ) {
        try {
            cout << b[i] << " ";
        } catch (BADINDEX) {
            errorMessage(cout);
        }
    }
    cout << "\n---------------------------\n\n";

    cout << "Testing operator=() and name object c...\n\n";
    List<int> c;
    c = a;

    cout << "---------------------------\nContents of c:\n";
    for (int i = 1; i <= 10; i++ ) {
        try {
            cout << c[i] << " ";
        } catch (BADINDEX) {
            errorMessage(cout);
        }
    }
    cout << "\n---------------------------\n\n";

    cout << "Test popBack(): ";
    try {
        a.popBack(x);
        cout << x << endl;
    } catch (BADINDEX) {
        errorMessage(cout);
    }

    cout << "Test popFront(): ";
    try {
        a.popFront(x);
        cout << x << endl;
    } catch  (BADINDEX) {
        errorMessage(cout);
    }

    cout << "---------------------------\nContents of a:\n";
    for (int i = 1; i <= 8; i++ ) {
        try {
            cout << a[i] << " ";
        } catch (BADINDEX) {
            errorMessage(cout);
        }
    }
    cout << "\n---------------------------\n\n";

    cout << "Testing getSize(): " << a.getSize() << " == 8 " << endl;
    cout << "Testing back(): " << a.back() << endl;

    cout << "\nTesting erase()...\n\n";
    a.erase();

    cout << "List should now be empty, running additional tests to confirm...\n\n";

    try {
        cout << "operator[1]: ";
        cout << a[1] << endl;
    } catch (BADINDEX) {
        errorMessage(cout);
    }

    try {
        cout << "popFront(): ";
        a.popFront(x);

    } catch (BADINDEX) {
        errorMessage(cout);
    }

    try {
        cout << "popBack(): ";
        a.popBack(x);

    } catch (BADINDEX) {
        errorMessage(cout);
    }

    try {
        cout << "front(): ";
        a.front();

    } catch (BADINDEX) {
        errorMessage(cout);
    }

    try {
        cout << "back(): ";
        a.back();

    } catch (BADINDEX) {
        errorMessage(cout);
    }

    return 0;
}

void errorMessage(ostream &out) {
    out << "Bad Index\n";
}
