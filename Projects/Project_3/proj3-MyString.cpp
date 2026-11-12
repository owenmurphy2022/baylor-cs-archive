/*
 * file: proj3-MyString.cpp
 * author: Owen Murphy
 * course: CSI 1440
 * assignment: project 3
 * due date: 02/03/2020
 *
 * date modified: 01/27/2020
 *      - file created
 *
 * Implementation File of header file
 */

#include "proj3-MyString.h"

MyString::MyString() {
    this->size = 0;
    this->capacity = 10;
    this->data = new char[capacity];
    this->data[size] = '\0'; // setting the null terminator at position zero
}

MyString::MyString(const char *charParam) {

    this->size = 0;
    this->capacity = 10;
    // find out the length of the array of characters the character array is pointing to.
    while (charParam[this->size] != '\0') {
        this->size++;
    }
    while (this->capacity < this->size) {
        this->capacity *= 2; // doubling the capacity if it is less than size
    }

    // make capacity not be less than 25% occupied
    if ((static_cast<double>(this->size)/this->capacity) < .25) {
        this->capacity /= 2;
    }

    this->data = new char[this->capacity]; // declaring the array of characters with an adequate capacity

    for (int i = 0; i < this->size; i++) {
        this->data[i] = charParam[i];
    }
    this->data[size] = '\0';
}

MyString::~MyString() {
    delete [] data;
}

MyString::MyString(const MyString& strObj) {
    this->size = strObj.size;
    this->capacity = strObj.capacity;
    this->data = new char[capacity]; // creating a pointer to the newly created dynamic array

    // Copying the the values from strObj parameter to this obj
    for (int i = 0; i < this->size; i++) {
        this->data[i] = strObj.data[i];
    }
    this->data[size] = '\0';
}

MyString& MyString::operator=(const MyString& strObj) {
    if (this != &strObj) { // only execute if statement if they are not the same object
        delete [] this->data;

        this->size = strObj.size;
        this->capacity = strObj.capacity;
        this->data = new char[this->capacity];
        for (int i = 0; i < this->size; i++) {
            this->data[i] = strObj.data[i];
        }

        this->data[this->size] = '\0';
    }
    return *this;
}

bool MyString::operator == (const MyString& strObj) const {
    bool equivalent = true;
    equivalent = (this->size == strObj.size) && (this->capacity == strObj.capacity);

    for (int i = 0; (i < this->size) && equivalent ; i++) {
        equivalent = (this->data[i] == strObj.data[i]); // comparing the each data
    }

    return equivalent;
}

char& MyString::operator[](int num) {
    // Need to check that the integer passed in is in the valid range of the array
    if (num < this->size) {
        return this->data[num];
    }
    else {
        return this->data[this->size - 1];
    }
}

void MyString::operator += (const MyString& strObj) {

    // Temporary variable to hold contents
    this->capacity += strObj.capacity;
    char *temp = new char[this->capacity];

    // Fill the temp with the first one to save the contents
    for (int i = 0; i < this->size; i++) {
        temp[i] = this->data[i];
    }

    delete [] this->data;
    this->data = temp;
    temp = nullptr;

    // now adding the values of strObj
    for (int i = 0; i < strObj.size; i++) {
        this->data[this->size + i] = strObj.data[i];

    }
    this->data[this->size] = '\0';
}

MyString MyString::operator + (const MyString& strObj) const {
    // Using our handy dandy new overloaded operator functions
    MyString newString(*this);
    newString += strObj;
    return newString;
}

void MyString::getline(istream& in, char delimi) {
    char eachChar;

    this->size = 0;
    in.get(eachChar);
    while (eachChar != delimi) {
        if (this->size >= this->capacity) {
            this->capacity *= 2;
            if (((static_cast<double>(this->size))/this->capacity) < 0.25) {
                this->capacity /= 2; // resize the capacity so greater than 25% is being occupied
            }

            char *temp = new char[this->capacity];
            for (int i = 0; i < this->size; i++) {
                temp[i] = this->data[i];
            }
            delete [] this->data;
            this->data = temp;
            temp = nullptr;
        }
        this->data[size] = eachChar;
        this->size++;
        in.get(eachChar);
    }
    this->data[size] = '\0';
}

int MyString::length() const {
    return size;
}

void MyString::displayState(ostream &out) {
    // Writes the state of each data member to the passed ostream
    out << "Size: " << this->size << endl;
    out << "Capacity: " << this->capacity << endl;
    out << "Data: " << this->data << endl;
}

ostream& operator<<(ostream& out, MyString& strObj) {
    out << "Size: " << strObj.size << endl;
    out << "Capacity: " << strObj.capacity << endl;
    out << "Data: " << strObj.data << endl;

    return out;
}