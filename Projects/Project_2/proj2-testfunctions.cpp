/*
 * file: proj2-testfunctions.cpp
 * author: Owen Murphy
 * course: CSI 1440
 * assignment: project 2
 * due date: 01/27/2020
 *
 * date modified: 01/24/2020
 *      - File created
 * date modified: 01//27/2020
 *      - properly testing all the functions
 *
 * testing driver to test all function apart from using them
 */

#include <iostream>
#include "proj2-matrix.hpp"
#include <cstdlib> // rand()

using namespace std;

const int ROWS = 5;
const int COLUMNS = 5;
int main() {

    // Data Abstraction
    int rowSum = 0, columnSum = 0;

    // using this to randomly put numbers inside the function
    srand(time(NULL));

    cout << "\nCreating the 2D matrix:\n";
    int **matrixOwen = create2DMatrix(ROWS, COLUMNS);;

    cout << "\nTesting \"addMatrixValue\" by putting 1 in each value\n";
    for (int row = 0; row < ROWS; row++) {

        for (int col = 0; col < COLUMNS; col++) {
            addMatrixValue(matrixOwen, row, col, 1);
        }
    }
    displayMatrix(cout, matrixOwen, ROWS, COLUMNS);

    cout << "\nIt works, now randomizing the entries in the matrix\n";
    for (int rows = 0; rows < ROWS; rows++) {

        for (int columns = 0; columns < COLUMNS; columns++) {
            addMatrixValue(matrixOwen, rows, columns, rand() % 10); // populating  the matrix
        }
    }

    cout << "\nTesting \"displayMatrix\"\n";
    displayMatrix(cout, matrixOwen, ROWS,COLUMNS);

    cout << "\nTesting the \"sumMatrixColumn\" function\n";
    for (int col = 0; col < COLUMNS; col++) {
        columnSum = sumMatrixColumn(matrixOwen, col, ROWS);
        cout << col + 1 << " = " << columnSum << endl;
    }

    cout << "\nTesting the \"sumMatrixRow\" function\n";
    for (int row = 0; row < ROWS; row++) {
        rowSum = sumMatrixRow(matrixOwen, row, COLUMNS);
        cout << row + 1 << " = " << rowSum << endl;
    }

    cout << "\nDeleting matrix" << endl;

    delete2DMatrix(&matrixOwen, ROWS);

    cout << "Matrix deleted\n";

    return 0;
}