

#ifndef PROJECT_11_PROJ11_MYVECTOR_H
#define PROJECT_11_PROJ11_MYVECTOR_H

#include "proj11-ContainerIfc.h"
#include <iostream>

using namespace std;

template <class T>
class MyVector : public ContainerIfc <T> {
public:
    MyVector();
    ~MyVector();
    MyVector<T>& operator=(const MyVector&);
    MyVector(const MyVector&);
    MyVector<T>& pushFront(T);
    MyVector<T>& pushBack(T);
    MyVector<T>& popFront(T&);      // bad
    MyVector<T>& popBack(T&);       // bad
    T front();                      // bad
    T back ();                      // bad
    T& operator [] (int);           // bad
    int getSize();
    bool isEmpty();
    void erase();

    void display (ostream&);

protected:
    T *data;
    int size;
    int capacity;
    void grow();
    void shiftRight();
    void shiftLeft();

};

template <class T>
MyVector<T>::MyVector() {
    this->size = 0;
    this->capacity = 5;
    this->data = new T[this->capacity];
}

template <class T>
MyVector<T>::~MyVector() {
    delete [] this->data;
}

template <class T>
MyVector<T> &MyVector<T>::operator=(const MyVector<T> &that) {
    if (this != &that) {
        delete [] this->data;

        this->size = that.size;
        this->capacity = that.capacity;
        this->data = new T[this->capacity];

        for (int i = 0; i < this->size; i ++) {
            this->data[i] = that.data[i];
        }
    }
    return *this;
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
MyVector<T> &MyVector<T>::pushFront(T data) {
    if (this->size >= this->capacity) {
        grow();
    }

    /* Open space at beginning for value to be stored */
    shiftRight();

    this->data[0] = data;
    this->size++;

    return *this;
}

template <class T>
MyVector<T> &MyVector<T>::pushBack(T data) {
    if (this->size >= this->capacity) {
        grow();
    }

    this->data[this->size++] = data;

    return *this;
}

template <class T>
MyVector<T> &MyVector<T>::popFront(T &data) {
    if (isEmpty()) {
        throw BADINDEX();
    } else {
        data = this->data[0];

        shiftLeft();
    }
    return *this;
}

template <class T>
MyVector<T> &MyVector<T>::popBack(T &data) {
    if (isEmpty()) {
        throw BADINDEX();
    } else {
        data = this->data[--this->size];
    }

    return *this;
}

template <class T>
T MyVector<T>::front() {
    if (isEmpty()) {
        throw BADINDEX();
    } else {
        return this->data[0];
    }
}

template <class T>
T MyVector<T>::back() {
    if (isEmpty()) {
        throw BADINDEX();
    } else {
        return this->data[this->size - 1];
    }
}

template <class T>
T& MyVector<T>::operator[](int ndx) {
    if (ndx < 0 || ndx >= this->size) {
        throw BADINDEX();
    } else {
        return this->data[ndx];
    }
}

template <class T>
int MyVector<T>::getSize() {
    return this->size;
}

template <class T>
bool MyVector<T>::isEmpty() {
    bool empty = (this->size == 0);

    return empty;
}

template <class T>
void MyVector<T>::grow() {
    this->capacity *= 2;

    T *temp = new T[this->capacity];

    for (int i = 0; i < this->size; i++) {
        temp[i] = this->data[i];
    }

    delete [] this->data;
    this->data = temp;
    temp = nullptr;
}

template <class T>
void MyVector<T>::shiftLeft() {
    T temp = this->data[--this->size];
    T var;
    for (int i = this->size - 2; i >= 0; i--) {
        var = temp;
        temp = this->data[i];
        this->data[i] = var;
    }
}

template <class T>
void MyVector<T>::shiftRight() {
    T temp = this->data[0];

    for (int i = 1; i <= this->size; i++) {
        T var = temp;
        temp = this->data[i];
        this->data[i] = var;
    }
}

template<class T>
void MyVector<T>::erase() {

}

template <class T>
void MyVector<T>::display(ostream& out) {

    out << "Size: " << this->size << endl;
    out << "Capacity: " << this->capacity << endl;

    for (int i = 0; i < this->size; i++) {
        out << this->data[i] << " ";
    }
    out << endl << endl;
}

#endif //PROJECT_11_PROJ11_MYVECTOR_H
