/*
 * file: main.cpp
 * author: Owen Murphy
 * assignment title: 3 way MergeSort
 * assignment description: recreate MergeSort and instead divides by 3's and does
 *      a 3 way merge sort
 * due date: September 4, 2020
 * date created: August 29, 2020
 * date last modified: September 4, 2020
 */

/*
 * Data Abstraction:
 * Input:
 * Process:
 * Output:
 * Assumptions:
 */

#include <iostream> // cin, cout
#include <fstream>  // fstream
#include <string> // string

using namespace std; // introducing namespace std

/*
 * merge()
 *
 * this function takes an array, with 4 indices that splits it into 3rds. Takes
 * the 3 sorted arrays and merges them into 1 array, sorted.
 *
 * parameters:
 *  int *: stores pointer to array
 *  int: stores first index of array
 *  int: stores 2nd index of array
 *  int: stores 3rd index of array
 *  int: stores last index of array
 *
 * return:
 *  returns nothing
 */
void merge(int *, int, int, int, int);

/*
 * mergeSort()
 *
 * takes in array and divides the array by 3rds, recursively.
 *
 * parameters:
 *  int *: stores pointer to array
 *  int: stores first index of array
 *  int: stores last index of array
 *
 * return:
 *  returns nothing
 */
void mergeSort(int *, int , int );

/*
 * resize()
 *
 * takes in an array and resizes it if needed
 *
 * parameters:
 *  int *: stores pointer to array
 *  int *: stores pointer to size
 *  int *: stores pointer to capacity
 */
int *resize(int *a, int *size, int *capacity);

/*
 * main function
 */
int main() {

    // Data Abstraction
    int size = 0;                   // # items in array
    int capacity = 10;              // max length of array
    int *array = new int[capacity]; // stores integers from oFile
    int i;                          // used for indexing array
    fstream file;                   // store handle to file
    string fileName;                // stores file name input by user


    // User Input
    cout << "Enter file name: ";
    getline(cin, fileName);

    file.open(fileName);

    /* check if file opened */
    if (!file) {

        /* report error and quit program if file did not open */
        cout << "Error, file not open.";
        exit(0);
    }

    /* read integers from file into array */
    while (file >> array[size]) {
        array = resize(array, &size, &capacity);
        size++;
    }

    file.close();


    // Data Processing & Output

    /* call Merge sort to sort integers */
    mergeSort(array, 0, size - 1);

    /* sorted.txt will be file containing sorted integers */
    file.open("sorted.txt");

    /* check if file opened */
    if (!file) {
        cout << "Error, file not open.\n";
        exit(0);
    }

    /* print sorted numbers to output file */
    for (i = 0; i < size; i++) {
        file << array[i] << endl;
    }

    file.close();

    return 0;
}


void mergeSort(int *array, int left, int right) {
    if (left < right) {
        int factor = (right + 1 - left) / 3; // stores offset amount in each sub
                                             // array

        /* returns if the array has < 3 items */
        if (!factor) {

            /* sorting 2 integers in an array */
            if (array[left] > array[right]) {

                /* swap method */
                int temp = array[left];
                array[left] = array[right];
                array[right] = temp;
            }
            return;
        }

        /* find the middle two indices of array to split in 3rds */
        int leftMid = left + factor - 1, rightMid = left + factor * 2 - 1;

        /* recursively split the array in 3rds */
        mergeSort(array, left, leftMid);
        mergeSort(array, left + factor, rightMid);
        mergeSort(array, left + factor * 2, right);

        /* merge the 3 arrays */
        merge(array, left, leftMid, rightMid, right);
    }
}

void merge(int *array, int left, int leftMid, int rightMid, int right) {

    int i;                        // index the 1st sub array
    int j;                        // index the 2nd sub array
    int k;                        // index the 3rd sub array
    int m = left;                 // index main array
    int n1 = leftMid - left + 1;  // size of 1st sub array
    int n2 = rightMid - leftMid;  // size of 2nd sub array
    int n3 = right - rightMid;    // size of 3rd sub array

    /* create empty temp arrays */
    int *leftArr = new int[n1];
    int *midArr = new int[n2];
    int *rightArr = new int[n3];

    /* fill 1st sub array */
    for (i = 0; i < n1; i++) {
        leftArr[i] = array[left + i];
    }

    /* fill 2nd sub array */
    for (j = 0; j < n2; j++) {
        midArr[j] = array[leftMid + 1 + j];
    }

    /* fill 3rd sub array */
    for (k = 0; k < n3; k++) {
        rightArr[k] = array[rightMid + 1 + k];
    }

    i = 0; // index the 1st sub array
    j = 0; // index the 2nd sub array
    k = 0; // index the 3rd sub array

    /* choose smallest int of 3 array till one array has no more */
    while (i < n1 && j < n2 && k < n3) {
        if (leftArr[i] <= midArr[j]) {

            if (leftArr[i] <= rightArr[k]) {
                array[m++] = leftArr[i++];
            } else {
                array[m++] = rightArr[k++];
            }
        } else {
            if (midArr[j] <= rightArr[k]) {
                array[m++] = midArr[j++];
            } else {
                array[m++] = rightArr[k++];
            }
        }
    }

    /* fill in with items from the first and second sub arrays */
    while (i < n1 && j < n2) {
        if (leftArr[i] <= midArr[j]) {
            array[m++] = leftArr[i++];
        } else {
            array[m++] = midArr[j++];
        }
    }

    /* fill in with items from the first and third arrays */
    while (i < n1 && k < n3) {
        if (leftArr[i] <= rightArr[k]) {
            array[m++] = leftArr[i++];
        } else {
            array[m++] = rightArr[k++];
        }
    }

    /* fill in with items from the second and third arrays */
    while (j < n2 && k < n3) {
        if (midArr[j] <= rightArr[k]) {
            array[m++] = midArr[j++];
        } else {
            array[m++] = rightArr[k++];
        }
    }

    /* fill with the rest of 1st sub array */
    while (i < n1) {
        array[m++] = leftArr[i++];
    }

    /* fill with rest of 2nd sub array */
    while (j < n2) {
        array[m++] = midArr[j++];
    }

    /* fill w/ rest of 3rd sub array */
    while (k < n3) {
        array[m++] = rightArr[k++];
    }
}

int *resize(int *a, int *size, int *capacity) {
    if (*size >= *capacity) {
        *capacity *= 2;

        int *temp = new int[*capacity];
        for (int i = 0; i < *size; i++) {
            temp[i] = a[i];
        }

        delete [] a;
        a = temp;
    }
    return a;
}