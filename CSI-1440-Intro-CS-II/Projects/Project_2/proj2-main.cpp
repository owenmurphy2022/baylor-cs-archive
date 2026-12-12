/*
 * file: proj2-main.cpp
 * author: Owen Murphy
 * course: CSI 1440
 * assignment: project 2
 * due date: 01/27/2020
 *
 * date modified: 01/24/2020
 *      - File created
 * date modified: 01/26/2020
 *      - driver implemented
 *
 * this is the solution driver
 */

#include "proj2-matrix.hpp"
#include <fstream>

using namespace std;

int main () {

    // Data Abstraction
    ifstream inputFile;
    int numRow = 3, numCol = 5, row, col, value;
    int sum;

    // User Input
    inputFile.open("matrix.dat");
    inputFile >> numRow >> numCol;

    // Creating 2D Dynamically allocated array
    int **TwoDimMatrix = create2DMatrix(numRow, numCol);

    // set all values to 0;
    for (int rowVar = 0; rowVar < numRow; rowVar++) {
        for (int colVar = 0; colVar < numCol; colVar++)  {
            addMatrixValue(TwoDimMatrix, rowVar, colVar, 0);
        }
    }

    // reading in the values from the .dat file to fill in the matrix
    while (inputFile >> row >> col >> value) {
        if (((row >= 0) && (row < numRow)) && ((col >= 0) && (col < numCol))) {
            addMatrixValue(TwoDimMatrix, row, col, value);
        }
    }
    inputFile.close();
    // Data Processing && Output

    // Displaying the matrix
    cout << "Matrix\n";
    displayMatrix(cout, TwoDimMatrix, numRow, numCol);

    // Calculating the row sum
    cout << "Row Sum\n";
    for (int rowVar = 0; rowVar < numRow; rowVar++) {
        sum = sumMatrixRow(TwoDimMatrix, rowVar, numCol);
        cout << rowVar << " = " << sum << endl;
    }

    // Calculating the column sum
    cout << "\nColumn Sum\n";
    for (int colVar = 0; colVar < numCol; colVar++) {
        sum = sumMatrixColumn(TwoDimMatrix, colVar, numRow);
        cout << colVar << " = " << sum << endl;
    }

    delete2DMatrix(&TwoDimMatrix, numRow);

    return 0;
}