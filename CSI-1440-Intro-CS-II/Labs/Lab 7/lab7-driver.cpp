/**
 * file: lab7-driver.cpp
 * author: Owen Murphy
 * course: CSI 1440
 * assignment: Lab 7
 * due date: 04/24/2020
 *
 * date modified: 04/19/2020
 *      - file created and functions tested
 * date modified: 04/21/2020
 *      - functions tested
 * date modified: 04/24/2020
 *      - corrected due date
 */

#include "lab7-ListNode.h"

using namespace std;

int main() {

    ListNode *list = nullptr;

    cout << "Testing insert return pointer and void functions...\n \n";

    insert(&list, "?");
    insert(&list, "ok");
    insert(&list, "you");
    list = insert(list, "are");
    list = insert(list, "World");
    list = insert(list, "Hello");
    cout << "printForward: ";
    printForward(cout, list);

    cout << "\n\nprintReverse: ";
    printReverse(cout, list);

    cout << "\n\nTesting remove function returning pointer and void function...\n\n";

    remove(&list);
    remove(&list);
    remove(&list);
    list = remove(list);
    list = remove(list);
    list = remove(list);

    cout << "printForward: ";
    printForward(cout, list);
    cout << "\n\nlist is empty now testing remove functions with empty list...\n";
    remove(&list);
    remove(&list);
    remove(&list);
    list = remove(list);
    list = remove(list);
    list = remove(list);

    return 0;
}
