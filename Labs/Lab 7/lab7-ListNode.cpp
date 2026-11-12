/**
 * file: lab7-ListNode.cpp
 * author: Owen Murphy
 * course: CSI 1440
 * assignment: Lab 7
 * due date: 04/24/2020
 *
 * date modified: 04/19/2020
 *      - file created and functions implemented
 * date modified: 04/24/2020
 *      - corrected due date
 *      - added in line comments
 */


#include "lab7-ListNode.h"

#include <utility>

ListNode *insert( ListNode *ptr, string val) {

    /* Creating new node and inserting it at the front */
    ListNode *temp = new ListNode;
    temp->next = ptr;
    temp->data = val;

    return temp;
}

void insert (ListNode **ptr, string val) {

    /* Creating new node and inserting it at the front */
    ListNode *temp = new ListNode;
    temp->next = *ptr;
    temp->data = val;
    *ptr = temp;
}

ListNode *remove( ListNode *ptr) {

    /* delete only if ptr points to a node */
    if (ptr != nullptr) {
        ListNode *temp = ptr->next;
        delete ptr;
        return temp;
    }
    return ptr;
}

void remove ( ListNode **ptr) {

    /* Remove the node at front if there is a node */
    if (*ptr != nullptr) {
        ListNode *temp = (*ptr)->next;
        delete *ptr;
        *ptr = temp;
    }
}

void printForward(ostream &out, ListNode *ptr) {

    /* Traverse list and print each one */
    while (ptr != nullptr) {
        ListNode *temp = ptr->next;
        out << ptr->data << " ";
        ptr = temp;
    }

}

void printReverse (ostream &out, ListNode *ptr) {

    /* Go from end and traverse backwards printing each node */
    if (ptr != nullptr) {
        printReverse(out, ptr->next);
        out << ptr->data << " ";
    }
}
