/**
 * file: lab7-ListNode.h
 * author: Owen Murphy
 * course: CSI 1440
 * assignment: Lab 7
 * due date: 04/24/2020
 *
 * date modified: 04/19/2020
 *      - file created
 *      - class created
 * date modified: 04/21/2020
 *      - header comments added
 */

#ifndef LAB_7_LAB7_LISTNODE_H
#define LAB_7_LAB7_LISTNODE_H

#include <iostream>
#include <string>

using namespace std;

struct ListNode{
    string data;
    ListNode *next;
};

/**
 * insert
 *
 * function places data element val in the front on list
 *
 * parameters:
 *      *ptr: stores the address of a list
 *      val: stores value for the node to be inserted
 *
 * output:
 *      return: pointer to list
 *      reference parameters: none
 *      stream: none
 */
ListNode *insert( ListNode *ptr, string val);

/**
 * insert
 *
 * function places data element val in the front on list
 *
 * parameters:
 *      **ptr: stores a pointer to the list
 *      val: stores value for the node to be inserted
 *
 * output:
 *      return: nothing
 *      reference parameters: none
 *      stream: none
 */
void insert (ListNode **ptr, string val);

/**
 * remove
 *
 * function removes a data element at the beginning of the list
 *
 * parameters:
 *      *ptr: stores address of the list
 *
 * output:
 *      return: pointer to list
 *      reference parameters: none
 *      stream: none
 */
ListNode *remove( ListNode *ptr);

/**
 * remove
 *
 * function removes a data element at the beginning of the list
 *
 * parameters:
 *      **ptr: stores pointer to the list
 *
 * output:
 *      return: nothing
 *      reference parameters: none
 *      stream: none
 */
void remove ( ListNode **ptr);

/**
 * printForward
 *
 * function prints the list from front to back
 *
 * parameters:
 *      *ptr: stores address of the list
 *      &out: place output on the buffer
 *
 * output:
 *      return: nothing
 *      reference parameters: ostream out for output
 *      stream: out to log to the console.log
 */
void printForward(ostream &out, ListNode *ptr);

/**
 * printReverse
 *
 * function prints the list in reverse order
 *
 * parameters:
 *      &out: send output on buffer
 *
 * Output:
 *      return nothing
 *      reference parameters: out for output
 *      stream: out to log to the console.log
 */
void printReverse (ostream &out, ListNode *ptr);

#endif //LAB_7_LAB7_LISTNODE_H
