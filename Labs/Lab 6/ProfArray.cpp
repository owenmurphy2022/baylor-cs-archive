//
//  ProfArray.cpp
//
//
//  Created by Aars Matthew on 2/19/18.
//

#include "ProfArray.h"

ProfArray::ProfArray() {
    this->capacity = 5;
    this->used = 0;
    this->data = new int[this->capacity];
}

ProfArray::~ProfArray() {
    delete [] this->data;
}

ProfArray::ProfArray(const ProfArray &that) {
    if( this != &that){
        this->capacity = that.capacity;
        this->used = that.used;
        this->data = new int[this->capacity];
        for( int i = 0; i < this->used; i++ ) {
            this->data[i] = that.data[i];
        }
    }
}

ProfArray& ProfArray::operator=(const ProfArray &that) {
    if( this != &that){
        this->capacity = that.capacity;
        this->used = that.used;
        delete [] this->data;
        this->data = new int[this->capacity];
        for( int i = 0; i < this->used; i++ ) {
            this->data[i] = that.data[i];
        }
    }
    return *this;
}

int ProfArray::getUsed() {
    return this->used;
}

bool ProfArray::isEmpty() {
    return this->used == 0;
}

int& ProfArray::operator[]( int ndx ) {
    return this->data[ndx];
}