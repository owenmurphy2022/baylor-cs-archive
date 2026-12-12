/**
 * file: proj9-MyVector.h
 * author: Owen Murphy
 * course: CSI 1440
 * assignment: project 9
 * due date: 04/13/2020
 *
 * date modified: 04/07/2020
 *      - file created
 *      - constructors defined
 *
 * date modified: 04/08/2020
 *      - implemented more functionality with vector
 *      - tested the functions
 *
 * date modified: 04/09/2020
 *      - implemented more funcitonality with vector
 *      - tested the functions
 *      - implemented try, throw, and catch statements
 */

#ifndef PROJECT_9_PROJ9_MYVECTOR_H
#define PROJECT_9_PROJ9_MYVECTOR_H

#include "proj9-ContainerIfc.h"
#include <iostream>

using namespace std;

template <class T>
class MyVector : public ContainerIfc<T>
{
public:
    
    /**
     * MyVector
     *
     * default constructor sets values to default values
     *
     * parameters:
     *      none
     *
     * Output:
     *      return: none
     *      reference parameters: none
     *      stream: none
     */
    MyVector ();

    /**
     * ~MyVector
     *
     * destructor deletes memory from the heap
     *
     * parameters:
     *      none
     *
     * Output:
     *      return: none
     *      reference parameters: none
     *      stream: none
     */
    ~MyVector ();

    /**
     * MyVector(const MyVector&)
     *
     * copy constructor creates identical object
     *
     * parameters:
     *      &that: reference parameters from which to create a copy of
     *
     * Output:
     *      return: none
     *      reference parameters: constant MyVector object
     *      stream: none
     */
    MyVector (const MyVector&);

    /**
     * MyVector<T>& operator=(const MyVector&)
     *
     * overloaded assignment operator assigns current object to one passed in
     *
     * parameters:
     *      &that: reference parameters from which to create a copy of
     *
     * Output:
     *      return: a reference to itself
     *      reference parameters: constant MyVector object
     *      stream: none
     */
    MyVector<T>& operator = (const MyVector&);

    /**
     * MyVector<T>& pushFront(T)
     *
     * adds data elements to the front of the vector
     *
     * parameters:
     *      e: pass by value to copy to front of vector
     *
     * Output:
     *      return: a reference to itself
     *      reference parameters: none
     *      stream: none
     */
    MyVector<T>& pushFront(T);

    /**
     * pushBack(T)
     *
     * function stores data element e in end of the vector
     *
     * parameters:
     *      e: data type T to push in vector at end
     *
     * Output:
     *      return: a reference to self
     *      reference parameters: none
     *      stream: none
     */
    MyVector<T>& pushBack(T);

    /**
     * popFront
     *
     * removes a data element from the front of the data structure
     *
     * parameters:
     *      e: stores the value of deleted element
     *
     * Output:
     *      return: a reference to self
     *      reference parameters: data type T holds value of first element deleted
     *      stream: none
     */
    MyVector<T>& popFront(T&);

    /**
     * popBack
     *
     * function removes a data element from the rear (end) of the data structure (MyVector)
     *
     * parameters:
     *      e: stores the value of last element deleted
     *
     * Output:
     *      return: a reference to self
     *      reference parameters: data type T to store last element deleted
     *      stream: none
     */
    MyVector<T>& popBack(T&);

    /**
     * front
     *
     * function returns a copy of the fitrst data item in the MyVector
     *
     * parameters:
     *      none
     *
     * Output:
     *      return: a copy of the object at the beginning of the array
     *      reference parameters: none
     *      stream: none
     */
    T front();

    /**
     * back
     *
     * function returns a copy of the lasat data item in MyVector
     *
     * parameters:
     *      none
     *
     * Output:
     *      return: a copy of the object at the end of the array
     *      reference parameters: none
     *      stream: none
     */
    T back();

    /**
     * operator []
     *
     * function returns a reference to data element in MyVector
     *
     * parameters:
     *      n: stores the index of item to be returned
     *
     * Output:
     *      return: a reference to self
     *      reference parameters: none
     *      sream: none
     */
    T& operator [](int);

    /**
     * getSize
     *
     * function returns number of elements in the array
     *
     * parameters:
     *      none
     *
     * Output:
     *      return: an integer value representing the number of elements in the list
     *      reference parameters: none
     *      stream: none
     *
     */
    int getSize();

    /**
     * isEmpty
     *
     * function evaluates the state information of the list
     *
     * parameters:
     *      none
     *
     * Output:
     *      return: true if the MyVector is empty, false otherwise
     *      reference parameters: none
     *      stream: none
     */
    bool isEmpty();

    /**
     * erase
     *
     * erases the elements of the vector
     *
     * parameters:
     *      none
     *
     * Output:
     *      return: nothing
     *      reference parameters: none
     *      stream: none
     */
    void erase();

private:
    T    *data;
    int  size;
    int  capacity;

    /**
     * grow
     *
     * this function increases capacity of data by doubling the previous value and allocating the appropriate memroy
     * for data
     *
     * parameters:
     *      none
     *
     * Output:
     *      return: none
     *      reference parameters: none
     *      stream: none
     */
    void grow();

    /**
     * shiftRight
     *
     * This function shifts all values in the array one space to the right in place
     *
     * parameters:
     *      none
     *
     * Output:
     *      return: none
     *      reference parameters: none
     *      stream: none
     */
    void shiftRight();

    /**
     * shiftLeft
     *
     * Function shifts all values in the array one space to the left in place
     *
     * parameters:
     *      none
     *
     * Output:
     *      return: nothing
     *      reference parameters: none
     *      stream: none
     */
    void shiftLeft();
};


template <class T>
MyVector<T>::MyVector() {
    this->size = 0;
    this->capacity = 10;
    this->data = new T[this->capacity];
}

template <class T>
MyVector<T>::~MyVector() {
    delete [] this->data;
}

template <class T>
MyVector<T>::MyVector(const MyVector<T> &that) {
    this->size = that.size;
    this->capacity = that.capacity;
    this->data = new T[this->capacity];

    for (int i = 0; i < this->size; i++) {
        this->data[i] = that.data[i];
    }
}

template <class T>
MyVector<T> &MyVector<T>::operator=(const MyVector<T> &that) {
    if (this != &that) {
        delete [] this->data;

        this->size = that.size;
        this->capacity = that.capacity;
        this->data = new T[this->capacity];

        for (int i = 0; i < this->size; i++) {
            this->data[i] = that.data[i];
        }
    }
    return *this;
}

template <class T>
MyVector<T> &MyVector<T>::pushFront(T e) {

    /* first call shiftRight to open up a space */
    if (!isEmpty()) {
        shiftRight();
    }

    /* Now place e in the front */
    this->data[0] = e;
    this->size++;

    /* Allocate more memory if capacity is full */
    grow();

    return *this;
}

template <class T>
MyVector<T> &MyVector<T>::pushBack(T e) {

    /* Push to back and increment size */
    this->data[this->size++] = e;

    /* check to see if need to increase capacity */
    grow();

    return *this;
}

template <class T>
MyVector<T> &MyVector<T>::popFront(T &e) {

    /* check if array is not empty */
    if (isEmpty()) {
        throw BADINDEX();
    }
    else {
        /* store first value before delete it */
        e = this->data[0];

        /* call shift left to delete item */
        shiftLeft();
    }

    return *this;
}

template <class T>
MyVector<T> &MyVector<T>::popBack(T &e) {

    /* Check state of the array */
    if (isEmpty()) {
        throw BADINDEX();
    } else {
        e = this->data[--this->size];
    }

    return *this;
}

template <class T>
T MyVector<T>::front() {

    /* Check the state of the array */
    if (isEmpty()) {
        throw BADINDEX();
    } else {
        return this->data[0];
    }
}

template <class T>
T MyVector<T>::back() {

    /* Check the state of the array */
    if (isEmpty()) {
        throw BADINDEX();
    } else {
        return this->data[this->size - 1];
    }
}

template <class T>
T& MyVector<T>::operator[](int n) {

    /* Check if index is in range */
    if (n >= size || n < 0) {
        throw BADINDEX();
    } else {
        return this->data[n];
    }
}

template <class T>
int MyVector<T>::getSize() {
    return this->size;
}

template <class T>
bool MyVector<T>::isEmpty() {
    bool isEmpty;
    isEmpty = this->size == 0;
    return isEmpty;
}

template <class T>
void MyVector<T>::erase() {
    this->size = 0;
}

template <class T>
void MyVector<T>::grow() {
    if (this->size >= this->capacity) {
        this->capacity *= 2;

        T *temp = new T[this->capacity];
        for (int i = 0; i < this->size; i++) {
            temp[i] = this->data[i];
        }
        delete [] this->data;
        this->data = temp;
        temp = nullptr;
    }
}

template <class T>
void MyVector<T>::shiftRight() {
    T current, temp;

    /* initialize to the first element in array */
    current = this->data[0];

    /* going up to size for the additional spot */
    for (int i = 1; i <= this->size; i++) {
        temp = this->data[i];
        this->data[i] = current;
        current = temp;
    }
}

template <class T>
void MyVector<T>::shiftLeft() {

    /* shift values to the left */
    for (int i = 1; i < this->size; i ++ ) {
        T temp = this->data[i];
        this->data[i - 1] = temp;
    }

    /* decrement size for deleted element */
    this->size--;

}


#endif //PROJECT_9_PROJ9_MYVECTOR_H
