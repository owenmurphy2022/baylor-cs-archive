/*
 * file: arrayqueue-sutdent-proj2.h
 * author: Owen Murphy
 * course: CSI 3334
 * assignment: project 2
 * due date: 07-17-2020
 * version 1
 *
 * this file contains the implementaton of the arrayqueue-prof-proj.h file
 */

#ifndef IMPLEMENTATION_ARRAYQUEUE_STUDENT_PROJ2_H
#define IMPLEMENTATION_ARRAYQUEUE_STUDENT_PROJ2_H

/* An ArrayQueue is a queue based on an array. The array is a circular array.
 * The queue should grow dynamically if it gets full (it should double in
 * capacity each time it gets full).
 *
 * The default constructor creates an ArrayQueue that is empty but has some
 * capacity > 0. The copy constructor creates a deep copy of the given
 * ArrayQueue object. This means that it gets its own deep copy of the data.
 *
 * The destructor cleans up any memory that the ArrayQueue has dynamically
 * allocated, and sets the data members to look like the queue is empty.
 *
 * The add method adds an element to the back of the queue. The remove method
 * removes one item from the front of the queue. These methods should not move
 * any data already in the queue. The getFront method returns the item at the
 * front of the queue.
 *
 * The getLength function returns the length of the queue. If the length is 0,
 * the queue is considered to be empty.
 *
 * The operator= method first checks to see if the queue we are assigning to is
 * the same as this, and if not, makes a deep copy of the given queue.
 *
 * The doubleCapacity method doubles the capacity of the ArrayQueue, and updates
 * the data members so they are now valid for the newly allocated array.
 *
 * Note that even if some methods are not used in your project, you still need
 * to implement them all correctly!
 */

#include "arrayqueue-prof-proj2.h"
#include <cassert>



template <class Base>
ArrayQueue<Base>::ArrayQueue() {

    /* default values */
    this->capacity = 5;
    this->length   = 0;
    this->front    = 0;

    /* queue is empty */
    this->data = new Base[this->capacity];
}

template <class Base>
ArrayQueue<Base>::ArrayQueue(const ArrayQueue<Base> &q) {

    /* set *this value to parameter */
    this->capacity = q.capacity;
    this->length   = q.length;
    this->front    = q.front;
    this->data     = new Base[this->capacity];

    /* copy values from array to this->array */
    for (int i = 0; i < this->capacity; i++) {
        this->data[i] = q.data[i];
    }
}

template <class Base>
ArrayQueue<Base>::~ArrayQueue() {

    /* deallocate memory */
    delete [] this->data;
}

template <class Base>
void ArrayQueue<Base>::add(const Base &item) {

    /* increase size if needed */
    doubleCapacity();

    /* find index store item */
    int index = (this->length + this->front) % this->capacity;

    /* store item */
    this->data[index] = item;
    this->length++;
}

template <class Base>
void ArrayQueue<Base>::remove() {

    /* Check if array is not empty */
    if (this->length > 0) {

        /* set array to front */
        this->front = (this->front + 1) % this->capacity;
        this->length--;
    }
}

template <class Base>
const Base &ArrayQueue<Base>::getFront() const {
    return this->data[this->front];
}

template <class Base>
int ArrayQueue<Base>::getLength() const {
    return this->length;
}

template <class Base>
const ArrayQueue<Base> &ArrayQueue<Base>::operator=(const ArrayQueue<Base> &q) {

    /* check if this is not the same */
    if (this != &q) {
        delete [] this->data;

        /* set value to parameters */
        this->capacity = q.capacity;
        this->length   = q.getLength();
        this->front    = q.front;
        this->data     = new Base[this->capacity];

        /* copy array into this->array */
        for (int i = 0; i < this->capacity; i++) {
            this->data[i] = q.data[i];
        }
    }
    return *this;
}

template <class Base>
void ArrayQueue<Base>::doubleCapacity() {

    /* check if array needs to be resized */
    if (this->length >= this->capacity) {

        /* create new doubled */
        Base *temp = new Base[this->capacity*2];

        /* copy value from parameter to this->array */
        for (int i = 0; i < this->length; i++) {
            temp[i] = std::move(this->data[this->front]);
            this->front = (this->front + 1) % this->capacity;
        }

        /* redefine the data members accordingly */
        this->front     = 0;    // reset offset of front to 0
        this->capacity *= 2;    // double capacity
        delete [] this->data;   // deallocate memory
        this->data      = temp;  // this->array := doubled array
    }
}

#endif //IMPLEMENTATION_ARRAYQUEUE_STUDENT_PROJ2_H
