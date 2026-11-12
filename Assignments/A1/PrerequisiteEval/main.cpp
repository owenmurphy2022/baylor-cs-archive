/*
 * author: Owen Murphy
 * file: main.cpp
 * course: CSI 3471
 * assignment: Prerequisite evaluation
 * due date: August 28, 2020
 * date created: August 22, 2020
 * date last modified: August 28,2020
 */

#include <iostream>
#include <vector>
#include <fstream>

using namespace std;

/*
 * class NaN
 *
 * This class is used to throw if non-number exists in a file and catch the type
 * indicated that non an number has occurred when reading from the file.
 */
class NaN{};

/*
 * resize()
 *
 * function takes an array, size, and capacity and resizes it if necessary
 *
 * parameters:
 *      double *: dynamic array
 *      int *:    size of aarray
 *      int *:    capacity of array
 *
 * Output:
 *      return: the array, resized if needed, else returns the array passed in
 *      stream: none
 */
double *resize(double *, int *, int *);

int main(int argc, char **argv) {

    // Data Abstraction

    /* push_back is NOT allowed, USE append */
    int capacity = 10;      // holds max capacity of array
    int size = 0;           // holds current # of items in array
    double *numbers = new double[capacity];     // dynamic array, stores values
    fstream file;           // file stream to open and read from a file
    double temp;            // this will be used as a sum as well
    string clearBuff;       // stores the line containing non-number, discarded


    // User Input

    /* open the file */
    file.open(argv[1]);

    /* check if file opened */
    if (!file) {
        cout << "File not open.\n";
        exit(0);
    }

    /* loop while the file is not empty */
    while (file) {

        try {

            /* check if file read a number */
            if (file >> temp) {

                /* add the number to the collection */
                numbers[size++] = temp;

                /* resize the collection if needed */
                numbers = resize(numbers, &size, &capacity);
            } else {

                /* throw a class instantiation indicating non-number on line */
                throw NaN();
            }
        } catch (NaN) {

            /* a non-number has been detected. As such we ignore it */
            file.clear();
            getline(file, clearBuff);
        }
    }
    file.close();


    // Data Processing & Output

    /* sum up all values in the collection */
    temp = 0.0;
    for (int i = 0; i < size; i++) {
        temp += numbers[i];
    }

    /* print the result to the console */
    cout << "\nsum: " << temp << endl;

    /* deallocate memory */
    delete [] numbers;

    return 0;
}

double *resize(double *a, int *size, int *capacity) {
    if (*size >= *capacity) {
        *capacity *= 2;

        double *temp = new double[*capacity];
        for (int i = 0; i < *size; i++) {
            temp[i] = a[i];
        }

        delete [] a;
        a = temp;
    }
    return a;
}