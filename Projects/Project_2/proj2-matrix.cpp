/*
 * file: proj2-matrix.cpp
 * author: Owen Murphy
 * course: CSI 1440
 * assignment: project 2
 * due date: 01/27/2020
 *
 * date modified: 01/24/2020
 *      - File created
 * date modified: 01/26/2020
 *      - Finished implementation of h file
 *
 * implementation of the matrix related function file, included both in test and river files
 */

#include "proj2-matrix.hpp"
#include <iomanip>


int **create2DMatrix(int rows, int columns) {
    int **matrixPtr = new int *[rows];

    for (int i = 0; i < rows; i++) {
        matrixPtr[i] = new int[columns];
    }

    return matrixPtr;
}

void delete2DMatrix(int ***matrix, int rows) {

    for (int i = 0; i < rows; i++) {
        delete [] matrix[0][i];
    }
    delete [] matrix[0];
}

void addMatrixValue(int **matrix, int row, int column, int value) {
    matrix[row][column] = value;
}

int sumMatrixRow(int **matrix, int row, int column) {
    int sumRow = 0;

    for (int i = 0; i < column; i++) {
        sumRow += matrix[row][i];
    }

    return sumRow;
}

int sumMatrixColumn(int **matrix, int column, int rows) {
    int sumColumn = 0;

    for (int i = 0; i < rows; i++) {
        sumColumn += matrix[i][column];
    }

    return sumColumn;
}

void displayMatrix(ostream &out, int **matrix,int rows, int columns) {
    for (int row =  0; row < rows; row++) {

        for (int column = 0; column < columns; column++) {
            out << setw(5) << left << matrix[row][column];
        }
        out << endl;
    }
}
