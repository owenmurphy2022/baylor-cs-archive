/*
 * file: arrayheap-student-proj5.cpp
 * author: Owen Murphy
 * course: CSI 3334
 * assignment: program 3
 * due date: July  29, 2020
 *
 * version 1
 *
 * this file contains the implementation of the prof header file for ArrayHeap
 * class and its methods
 */

#ifndef P3_REALTIMEBATCHOS_SIMULATOR_ARRAYHEAP_STUDENT_PROJ5_H
#define P3_REALTIMEBATCHOS_SIMULATOR_ARRAYHEAP_STUDENT_PROJ5_H

#include "arrayheap-prof-proj5.h"
#include <algorithm>
#include <cmath>

using namespace std;

template <class Base>
ArrayHeap<Base>::ArrayHeap() {

    /* set default values */
    this->numItems = 0;
    this->capacity = 10;

    /* allocate empty arrayHeap */
    this->data             = new Base[this->capacity];
    this->heapAndFreeStack = new int[this->capacity];

    /* populate indices of heap array */
    for (int i = 0; i < this->capacity; i++) {
        this->heapAndFreeStack[i] = i;
    }
}

template <class Base>
ArrayHeap<Base>::ArrayHeap(const ArrayHeap<Base> &h) {

    /* set values to parameter's values */
    this->numItems = h.numItems;
    this->capacity = h.capacity;

    /* Allocate memory for copy of heaps */
    this->data             = new Base[this->capacity];
    this->heapAndFreeStack = new int[this->capacity];

    /* copy all the elements from to current new heap */
    for (int i = 0; i < this->capacity; i++) {
        this->data[i]             = h.data[i];
        this->heapAndFreeStack[i] = h.heapAndFreeStack[i];
    }
}

template <class Base>
ArrayHeap<Base>::~ArrayHeap() {

    /* deallocate memory */
    delete [] data;
    delete [] heapAndFreeStack;
}

template <class Base>
const ArrayHeap<Base> &ArrayHeap<Base>::operator=(const ArrayHeap<Base> &ah) {
    if (this != &ah) {

        /* free memory */
        delete [] this->heapAndFreeStack;
        delete [] this->data;

        /* set data members to parameter's data members */
        this->numItems = ah.numItems;
        this->capacity = ah.capacity;

        this->data = new Base[this->capacity];
        this->heapAndFreeStack = new int[this->capacity];

        /* copy parameters values of heap into new array heap */
        for (int i = 0; i < this->capacity; i++) {
            this->data[i] = ah.data[i];
            this->heapAndFreeStack[i] = ah.heapAndFreeStack[i];
        }
    }

    return *this;
}

template <class Base>
void ArrayHeap<Base>::insert(const Base &item) {

    /* double capacity if needed */
    doubleCapacity();

    /* insert item at the bottom of heap */
    this->data[this->heapAndFreeStack[this->numItems++]] = item;

    /* bubble the node up if needed */
    bubbleUp(this->numItems - 1);
}

template <class Base>
void ArrayHeap<Base>::removeMinItem() {

    /* remove min item and set lowest last element in roots position */
    swap(this->heapAndFreeStack[0], this->heapAndFreeStack[numItems - 1]);
    this->numItems--;


    bubbleDown(0);
}

template <class Base>
const Base &ArrayHeap<Base>::getMinItem() const {
    return this->data[this->heapAndFreeStack[0]];
}

template <class Base>
int ArrayHeap<Base>::getNumItems() const {
    return this->numItems;
}

template <class Base>
void ArrayHeap<Base>::doubleCapacity() {
    if (this->numItems >= this->capacity) {

        /* allocated double the capacity of memory */
        Base *tempData = new Base[this->capacity * 2];
        int  *tempHeap = new int[this->capacity * 2];

        /* copy values into new data and heap array */
        for (int i = 0; i < this->capacity; i++) {
            tempData[i] = this->data[i];
            tempHeap[i] = this->heapAndFreeStack[i];
        }

        /* populate doubled indices of heap array */
        for (int i = this->capacity; i < this->capacity * 2; i++) {
            tempHeap[i] = i;
        }

        /* delete old arrays */
        delete [] this->data;
        delete [] this->heapAndFreeStack;

        /* set new doubled data and heap arrays */
        this->data             = tempData;
        this->heapAndFreeStack = tempHeap;

        /* double capacity */
        this->capacity *= 2;
    }
}

template <class Base>
void ArrayHeap<Base>::bubbleUp(int ndx) {

    // Data Abstraction
    Base parentNode,                                // stores parent ndx in heap
         childNode;                                 // store child of parent
    int  parent = (int)floor(ndx - 1) / 2;  // store index of parent

    /* check that ndx node is not at root, and node < parent */
    while (ndx != 0 && this->data[this->heapAndFreeStack[ndx]] <
                       this->data[this->heapAndFreeStack[parent]]) {

        /* swap child node and parent node */
        swap(this->heapAndFreeStack[parent], this->heapAndFreeStack[ndx]);

        /* re-establish current & parent indices for bubble up */
        ndx = parent;
        parent = (int)floor(ndx-1)/2;
    }
}

template <class Base>
void ArrayHeap<Base>::bubbleDown(int ndx) {
    bool done = false;      // true is done bubbling, o.w. false and cont bubble

    /* find left and right child */
    int lChild = 2*(ndx + 1) - 1,
        rChild = 2*(ndx + 1);

    /* only if the root has children */
    while (lChild < this->numItems && !done) {

        /* child to be bubbled up */
        int lesserChild = lChild;

        /* check right Child exists and right child < left child */
        if (rChild < this->numItems &&
            this->data[this->heapAndFreeStack[rChild]] <
            this->data[this->heapAndFreeStack[lChild]]) {

            /* set child to be bubbled up to right child */
            lesserChild = rChild;
        }

        /* check if lesser child < curr node */
        if (this->data[this->heapAndFreeStack[lesserChild]] <
            this->data[this->heapAndFreeStack[ndx]]) {

            /* swap less and curr, and repeat */
            swap(this->heapAndFreeStack[lesserChild], this->heapAndFreeStack[ndx]);
            ndx = lesserChild;
        }

        /* if no swapping occurred, then we are done */
        else {
            done = true;
        }

        /* re-establish child & parent indices */
        lChild = 2*(ndx + 1) - 1,
        rChild = 2*(ndx + 1);
    }
}

#endif //P3_REALTIMEBATCHOS_SIMULATOR_ARRAYHEAP_STUDENT_PROJ5_H
