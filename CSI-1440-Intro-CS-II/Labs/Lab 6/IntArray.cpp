/**
 * file: IntArray.cpp
 * author: Owen Murphy
 * course: CSI 1440
 * assignment: Lab 6
 * due date: 03/30/2020
 *
 * date modified: 03/25/2020
 *      - file created
 *      - functions implemented
 */


#include "IntArray.h"

void IntArray::writeObject( ostream &out) {
    out.clear();
    out.seekp(0, ios::end);

    out.write( (char*) &this->used, sizeof(int));
    out.write( (char*) &this->capacity, sizeof(int));

    /* Write the array of integers to file */
    for (int i = 0; i < this->used; i++) {
        out.write( (char*) &this->data[i], sizeof(int));
    }


}

void IntArray::readObject( istream & in) {
    in.clear();
    in.seekg(0);
    in.read((char*) &this->used, sizeof(int));
    in.read((char*) &this->capacity, sizeof(int));
    delete [] this->data;
    this->data = new int[this->capacity];

    int i = 0;
    while(in && i < this->used) {
        in.read( (char*) &this->data[i], sizeof(int));
        i++;
    }

}

IntArray& IntArray::pushBack(int n) {
    if (this->used >= this->capacity) {
        this->capacity += 5;

        int *temp = new int[this->capacity];
        for (int i = 0; i < this->used; i++) {
            temp[i] = this->data[i];
        }

        delete [] this->data;
        this->data = temp;
    }
    this->data[this->used] = n;
    this->used++;

    return *this;
}

IntArray& IntArray::popBack( int &n) {
    n = this->data[--this->used];

    return *this;
}

string IntArray::toString() {
    stringstream strStream;

    strStream << "\t" << this->used
              << "\n\t" << this->capacity << "\n\t";
    for (int i = 0; i < this->used; i++) {
        strStream << this->data[i] << " ";
    }
    strStream << endl;

    return strStream.str();
}

void IntArray::quickSort() {
    qSort(data, 0, this->used - 1);
}

void IntArray::bubbleSort() {
    bSort(data, this->used);
}

void qSort( int *numbers, int i, int k) {
    int j;

    /* Base case: If there are 1 or zero elements to sort,
       partition is already sorted */
    if (i >= k) {
        return;
    }

    /* Partition the data within the array. Value j returned
       from partitioning is location of last element in low partition. */
    j = partition(numbers, i, k);

    /* Recursively sort low partition (i to j) and
       high partition (j + 1 to k) */
    qSort(numbers, i, j);
    qSort(numbers, j + 1, k);
}

int partition( int *numbers, int i, int k) {
    int l, h, midpoint, pivot, temp, done;

    /* Pick middle element as pivot */
    midpoint = i + (k - i) / 2;
    pivot = numbers[midpoint];

    done = false;
    l = i;
    h = k;

    while (!done) {

        /* Increment l while numbers[l[ < pivot */
        while ( numbers[l] < pivot) {
            ++l;
        }

        /* Decrement h while pivot < numbers[h] */
        while ( pivot < numbers[h]) {
            --h;
        }
        /* If there are zero or one elements remaining,
           all numbers are partitioned. Return h */
        if (l >= h) {
            done = true;
        }
        else {
            /* Swap numbers[l] and numbers[h],
               update l and h */
            temp = numbers[l];
            numbers[l] = numbers[h];
            numbers[h] = temp;

            ++l;
            --h;
        }
    }

    return h;
}

void bSort(int *numbers, int n) {
    for (int pass = 0; pass < n - 1; pass++) {

        for (int i = 0; i < n - pass - 1; i++ ){

            if (numbers[i + 1] < numbers[i]) {
                int temp = numbers[i + 1];
                numbers[i + 1] = numbers[i];
                numbers[i] = temp;
            }
        }
    }
}
