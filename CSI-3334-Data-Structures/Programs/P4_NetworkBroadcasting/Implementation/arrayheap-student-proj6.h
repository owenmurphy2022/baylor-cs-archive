/**
 * file: arrayheap-student-proj6.cpp
 * author: Owen Murphy
 * course: CSI 3334
 * assignment: Project 6
 * due date: 08/10/2020
 * verson: 1
 * This file contains the implementation of the professor arrayheap file
 */

#ifndef P4_NETWORKBROADCASTING_ARRAYHEAP_STUDENT_PROJ6_H
#define P4_NETWORKBROADCASTING_ARRAYHEAP_STUDENT_PROJ6_H


#include "arrayheap-prof-proj6.h"
#include <algorithm>
#include <iostream>

using namespace std;

template<class Base>
ArrayHeap<Base>::ArrayHeap() {

    /* set default values */
    this->capacity = 5;
    this->numItems = 0;

    /* allocate memory for empty array */
    this->dataToHeap        = new int[this->capacity];
    this->heapAndFreeStack  = new int[this->capacity];
    this->data              = new Base[this->capacity];

    /* pre-fill heapAndFreeStack and dataToHeap with indexes */
    for (int i = 0; i < this->capacity; i++) {
        this->heapAndFreeStack[i] = i;
        this->dataToHeap[i] = i;
    }
}

template<class Base>
ArrayHeap<Base>::ArrayHeap(const ArrayHeap<Base> &h) {

    /* copy param traits */
    this->capacity = h.capacity;
    this->numItems = h.numItems;

    /* allocate memory for empty array */
    this->dataToHeap        = new int[this->capacity];
    this->heapAndFreeStack  = new int[this->capacity];
    this->data              = new Base[this->capacity];

    /* copy over values from param to new arrays */
    for (int i = 0; i < this->capacity; i++) {
        this->dataToHeap[i] = h.dataToHeap[i];
        this->heapAndFreeStack[i] = h.heapAndFreeStack[i];
        this->data[i] = h.data[i];
    }
}

template<class Base>
ArrayHeap<Base>::~ArrayHeap() {

    /* deallocate memory */
    delete [] this->data;
    delete [] this->heapAndFreeStack;
    delete [] this->dataToHeap;
}

template<class Base>
const ArrayHeap<Base> &ArrayHeap<Base>::operator=(const ArrayHeap<Base> &ah) {
    if (this != &ah) {

        /* deallocate old memory */
        delete [] this->data;
        delete [] this->heapAndFreeStack;
        delete [] this->dataToHeap;

        /* set new traits for array */
        this->capacity = ah.capacity;
        this->numItems = ah.numItems;

        /* allocate new memory for arrays */
        this->dataToHeap        = new int[this->capacity];
        this->heapAndFreeStack  = new int[this->capacity];
        this->data              = new Base[this->capacity];

        /* copy over values from param to new arrays */
        for (int i = 0; i < this->capacity; i++) {
            this->dataToHeap[i] = ah.dataToHeap[i];
            this->heapAndFreeStack[i] = ah.heapAndFreeStack[i];
            this->data[i] = ah.data[i];
        }
    }
    return *this;
}

template<class Base>
int ArrayHeap<Base>::insert(const Base &item) {

    /* double capacity if needed */
    doubleCapacity();

    /* insert item at the bottom of heap */
    this->data[this->heapAndFreeStack[this->numItems++]] = item;

    /* bubble the node up if needed */
    bubbleUp(this->numItems - 1);

    return this->numItems - 1;
}

template<class Base>
void ArrayHeap<Base>::removeMinItem() {

    /* exchange dataToHeap with first and last data items */
    swap(this->dataToHeap[this->heapAndFreeStack[0]],
            this->dataToHeap[this->heapAndFreeStack[this->numItems - 1]]);

    /* swap the last and first item in heap */
    swap(this->heapAndFreeStack[0], this->heapAndFreeStack[this->numItems-1]);

    this->numItems--;

    bubbleDown(0);
}

template<class Base>
const Base &ArrayHeap<Base>::getMinItem() const {

    /* returning the minimum item */
    return this->data[0];
}

template<class Base>
int ArrayHeap<Base>::getNumItems() const {
    return this->numItems;
}

template<class Base>
bool ArrayHeap<Base>::isOnHeap(int key) const {

    /* returns true if key is in range */
    for (int i = 0; i < this->numItems; i++) {
        if (this->heapAndFreeStack[i] == key) {
            return true;
        }
    }

    /* not in range thus return false */
    return false;
}

template<class Base>
void ArrayHeap<Base>::changeItemAtKey(int key, const Base &newItem) {
    this->data[key] = newItem;

    /* test for bubble up */
    bubbleUp(this->dataToHeap[key]);

    /* test for bubble down */
    bubbleDown(this->dataToHeap[key]);
}

template<class Base>
void ArrayHeap<Base>::doubleCapacity() {

    /* Check if resize is needed */
    if (this->numItems >= this->capacity) {

        /* double the capacity of array */
        int *dataToHeapTemp     = new int[this->capacity * 2];
        int *heapFreeStackTemp  = new int[this->capacity * 2];
        Base *dataTemp          = new Base[this->capacity * 2];

        /* copy all values over */
        for (int i = 0; i < this->capacity; i++) {
            dataTemp[i] = this->data[i];
            heapFreeStackTemp[i] = this->heapAndFreeStack[i];
            dataToHeapTemp[i] = this->dataToHeap[i];
        }

        /* delete old memory */
        delete [] this->data;
        delete [] this->heapAndFreeStack;
        delete [] this->dataToHeap;

        /* set doubled arrays to this object */
        this->data = dataTemp;
        this->heapAndFreeStack = heapFreeStackTemp;
        this->dataToHeap = dataToHeapTemp;

        /* populate doubled indices */
        for (int i = this->capacity; i < this->capacity * 2; i++) {
            this->heapAndFreeStack[i] = i;
            this->dataToHeap[i] = i;
        }

        /* double rep of capacity */
        this->capacity *= 2;
    }
}

template<class Base>
void ArrayHeap<Base>::bubbleUp(int ndx) {

    // Data Abstraction
    int parent = (ndx - 1) / 2;  // store index of parent
    int itemBubble = ndx;

    /* check that ndx node is not at root, and node < parent */
    while (ndx != 0 && this->data[this->heapAndFreeStack[ndx]] <
                       this->data[this->heapAndFreeStack[parent]]) {

        /* swap child node and parent node in heap array*/
        swap(this->heapAndFreeStack[parent], this->heapAndFreeStack[ndx]);

        /* perform equivalent swap in dataToHeap */
        this->dataToHeap[itemBubble] = parent;
        this->dataToHeap[this->heapAndFreeStack[ndx]] = ndx;

        /* re-establish current & parent indices for bubble up */
        ndx = parent;
        parent = (ndx-1) / 2;
    }
}

template<class Base>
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

            swap(this->dataToHeap[this->heapAndFreeStack[lesserChild]],
                    this->dataToHeap[this->heapAndFreeStack[ndx]]);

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

#endif //P4_NETWORKBROADCASTING_ARRAYHEAP_STUDENT_PROJ6_H
