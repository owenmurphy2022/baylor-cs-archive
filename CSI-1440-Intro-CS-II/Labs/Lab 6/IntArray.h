/**
 * file: IntArray.h
 * author: Owen Murphy
 * course: CSI 1440
 * assignment: Lab 6
 * due date: 03/30/2020
 *
 * date modified: 03/25/2020
 *      - file created
 *      - class created
 */

#ifndef LAB_6_INTARRAY_H
#define LAB_6_INTARRAY_H

#include "ProfArray.h"
#include <iostream>
#include <sstream>
#include <string>
#include <sstream>

using namespace std;

class IntArray : public ProfArray {
protected:

public:
    void writeObject( ostream &) override;
    void readObject( istream &) override ;
    IntArray& pushBack(int) override ;
    IntArray& popBack( int &) override ;
    string toString() override ;


    void quickSort();
    void bubbleSort();


};

void qSort( int *, int, int);
int partition( int*, int, int);
void bSort(int *, int);


#endif //LAB_6_INTARRAY_H
