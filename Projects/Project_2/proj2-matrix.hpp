/*
 * file: proj2- matrix.hpp
 * author: Owen Murphy
 * course: CSI 1440
 * assignment: project 2
 * due date: 01/27/2020
 *
 * date modified: 01/24/2020
 *      - File created
 * This file provides prototypes for functions that act upon a dynamically allocated 2D array.
 */

#ifndef PROJECT_2_PROJ2_MATRIX_HPP
#define PROJECT_2_PROJ2_MATRIX_HPP

#include <iostream>
#include <fstream>


using namespace std;

/*
 * create2DMatrix
 *
 * This function allocates and returns a dynamically allocated 2D array sized [rows][columns].
 *
 * Parameters:
 *      rows:   the number of rows in the matrix
 *      columns:    the number of columns in the matrix
 *
 * Output:
 *      return: an address of the newly allocated matrix
 *      reference parameters: none
 *      stream: none
 */
int **create2DMatrix(int rows, int columns);

/*
 * delete2DMatrix
 *
 * This function dealocates the memory in a 2D array and sets the matrix reference to NULL
 *
 * Parameters:
 *      matrix: reference to a 2D array that has been allocated dynamically
 *      rows: the number of rows in the 2D array referred to by matrix
 *
 * Output:
 *      return: none
 *      reference parameters: deallocates 2D memory and assigns NULL
 *      stream: none
 */
void delete2DMatrix(int ***matrix, int rows);

/*
 * addMatrixValue
 *
 * This function stores a value in a 2D array at a [row][column] location
 *
 * Parameters:
 *      matrix: a 2D array
 *      row: row location to insert values
 *      column: column location to insert value
 *      value: value that should be inserted
 *
 * Output:
 *      return: none
 *      reference parameters: value stored in matrix
 *      stream: none
 */
void addMatrixValue(int **matrix, int row, int column, int value);

/*
 * sumMatrixRow
 *
 * This function computes the row sum of the given row in a 2D array
 *
 * Parameters:
 *      matrix: a 2D array
 *      row: the row to sum
 *      columns: the number of column in the 2D array
 *
 * Output:
 *      return: the row sum of the row passed
 *      reference parameters: matrix is left unchanged
 *      stream: none
 */
int sumMatrixRow(int **matrix, int row, int column);

/**
 * sumMatrixColumn
 *
 * This function computes the column sum of the given column in a 2D array
 *
 * Parameters:
 *      matrix: a 2D array
 *      column: the column to sum
 *      rows: the number of rows in the 2D array
 *
 * Output:
 *      return: the column sum of the column passed
 *      reference parameters: matrix is left unchanged
 *      stream: none
 */
int sumMatrixColumn(int **matrix, int column, int rows);

/*
 * This function display a 2D array in the follow format
 *      [0][0] [0][1] [0][2]
 *      [1][0] [1][1] [1][2]
 *
 * Parameters:
 *      out: stream for output
 *      matrix: a 2D array
 *      rows: the number of rows in the 2D array
 *      columns: the number of columns in the 2D array
 *
 * Output:
 *      return: none
 *      reference parameters: out is updated, matrix, remains unchanged
 *      stream: contents of matrix are inserted into stream
 */
void displayMatrix(ostream &out, int **matrix,int rows, int columns);

#endif //PROJECT_2_PROJ2_MATRIX_HPP
