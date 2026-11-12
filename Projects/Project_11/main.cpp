#include <iostream>
#include "proj11-MyVector.h"

using namespace std;

int main() {

    MyVector<int> vec;
    int x;

    for (int i = 1 ; i <= 4; i++) {
        vec.pushFront(i);
    }

    vec.display(cout);

    for (int i = 0 ; i <= 4; i++) {
        vec.pushBack(i);
    }

    vec.display(cout);

    cout << vec.front() << endl;
    cout << vec.back() << endl;
    cout << "[4]: " << vec[4] << endl;


    for (int i = 0; i < 10; i++) {
        try {
            vec.popFront(x);
        } catch (BADINDEX) {
            cout << "Caught it\n";
        }
    }
    try {
        cout << vec.front() << endl;
    } catch (BADINDEX) {
        cout << "Caught front\n";
    }
    try {
        cout << vec.back() << endl;
    } catch (BADINDEX) {
        cout << "Caught back\n";
    }
    try {
        cout << "[4]: ";
        cout << vec[4] << endl;
    } catch (BADINDEX) {
        cout << "CAught []\n";
    }
    vec.display(cout);





    return 0;
}
