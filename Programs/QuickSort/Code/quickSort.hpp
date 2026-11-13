/*
 file: quickSort.hpp
 author: Owen Murphy
 assignment title: How to Pick a Pivot
 assignment description: Using first, final random, and median-of-three pivots,
 demonstrate each given 4 input files
 due date: September 21, 2020
 date created: September 19, 2020
 date last modified: September 21, 2020
 */

#ifndef quickSort_hpp
#define quickSort_hpp

#include <algorithm>    // swap()
#include <stdlib.h>     // rand(), exit()
#include <time.h>       // time
#include <iostream>     // cout, cin, ostream
#include <fstream>      // ifstream
#include <iomanip>      // setw(), setfill()
#include <chrono>

using namespace std;    // introducing namespace
using namespace std::chrono;

/*
 quickSort_first()
 
 this methods takes in an array of integers and recursively sorts the left and
 right half of the array
 
 paramters:
    int *: holds the array of integers
    int: stores the lowest index of array
    int: stores the highest index of array
    int *: stores number of comparisons
 
 return:
    nothing
 */
void quickSort_first(int *, int, int, int *);

/*
 partition_first()
 
 this method finds the pivot using the first elemenent as pivot and partitions
 the array around the pivot element. Returns the index of the pivot
 
 parameters:
     int *: holds the array of integers
     int: stores the lowest index of array
     int: stores the highest index of array
     int *: stores number of comparisons
 
 return:
    integer represeting the index of pivot
 */
int partiition_first(int *, int, int, int *);

/*
 quickSort_final()
 
 this methods takes in an array of integers and recursively sorts the left and
 right half of the array
 
 paramters:
    int *: holds the array of integers
    int: stores the lowest index of array
    int: stores the highest index of array
 
 return:
    nothing
 */
void quickSort_final(int *, int, int, int *k);

/*
 partition_final()
 
 this method finds the pivot using the last elemenent as pivot and partitions
 the array around the pivot element. Returns the index of the pivot
 
 parameters:
     int *: holds the array of integers
     int: stores the lowest index of array
     int: stores the highest index of array
     int *: stores number of comparisons
 
 return:
    integer represeting the index of pivot
 */
int partiition_final(int *, int, int, int *k);

/*
 quickSort_random()
 
 this methods takes in an array of integers and recursively sorts the left and
 right half of the array
 
 paramters:
    int *: holds the array of integers
    int: stores the lowest index of array
    int: stores the highest index of array
 
 return:
    nothing
 */
void quickSort_random(int *, int, int, int *k);

/*
 partition_random()
 
 this method finds the pivot using a random elemenent as pivot and partitions
 the array around the pivot element. Returns the index of the pivot
 
 parameters:
     int *: holds the array of integers
     int: stores the lowest index of array
     int: stores the highest index of array
     int *: stores number of comparisons
 
 return:
    integer represeting the index of pivot
 */
int partiition_random(int *, int, int, int *k);

/*
 quickSort_median()
 
 this methods takes in an array of integers and recursively sorts the left and
 right half of the array
 
 paramters:
    int *: holds the array of integers
    int: stores the lowest index of array
    int: stores the highest index of array
 
 return:
    nothing
 */
void quickSort_median(int *, int, int, int *k);

/*
 partition_median()
 
 this method finds the pivot using the median-of-three elemenent as pivot and partitions
 the array around the pivot element. Returns the index of the pivot
 
 parameters:
     int *: holds the array of integers
     int: stores the lowest index of array
     int: stores the highest index of array
     int *: stores number of comparisons
 
 return:
    integer represeting the index of pivot
 */
int partiition_median(int *, int, int, int *k);


#endif /* quickSort_hpp */
