/*
file: Matrix.java
author: Owen Murphy
assignment title: Lab 2
assignment description: Demonstrate understanding of String, Array, Calender
due date: September 3, 2020
date created: September 3, 2020
date last modified: Septemeber 3, 2020
 */

package edu.baylor.ecs.csi3471.MurphyOwen.module3;

public class Matrix {

    int [][]matrix; // stores integers
    int row, col;   // represents 2d matrix size

    /*
     * Matrix()
     *
     * constructor that takes in two integer parameters and initializes the size of
     * matrix as well as fills it with random values
     *
     * parameters:
     *   width: stores # columns of the matrix
     *   height: stores # rows of the matrix
     *
     * return:
     *   not return type
     */
    public Matrix(int width, int height) {
        row = height;
        col = width;
        matrix = new int[row][col];

        /* traverse through 2d array */
        for (int i = 0; i < row; i++) {
            for (int j = 0; j < col; j++) {

                /* populate matrix w/ random values */
                matrix[i][j] = (int)(Math.random() * 100);
            }
        }
    }

    /*
     * addition()
     *
     * this method takes in a matrix object and adds its values to this matrix
     * object
     *
     * parameters:
     *   rhs: stores reference to matrix object passed in
     *
     * return:
     *   void return type. simply adds the two matrices
     */
    public void addition(Matrix rhs) {

        try {

            /* Checking for same size matrices */
            if (row == rhs.row && col == rhs.col) {

                /* traversing the 2D matrices */
                for (int i = 0; i < row; i++) {
                    for (int j = 0; j < col; j++) {

                        /* performing addition */
                        matrix[i][j] += rhs.matrix[i][j];
                    }
                }
            } else {
                throw new IllegalArgumentException("Illegal param list");
            }

        } catch (IllegalArgumentException exe) {
            exe.printStackTrace();
        }
    }

    /*
     * Subtraction()
     *
     * this method, similar to addition(), takes in a reference to a matrix object.
     * It subtracts the matrix passed in from this matrix.
     *
     * parameters:
     *   rhs: stores reference to matrix object passed in
     *
     * return:
     *   void, returns nothing.
     */
    public void subtraction(Matrix rhs) {

        try {

            /* check for same size matrices */
            if (row == rhs.row && col == rhs.col) {

                /* Traverse the 2D matrices */
                for (int i = 0; i < row; i++) {
                    for (int j = 0; j < col; j++) {

                        /* performing subtraction */
                        matrix[i][j] -= rhs.matrix[i][j];
                    }
                }
            } else {
                throw new IllegalArgumentException("Illegal param list");
            }

        } catch (IllegalArgumentException exe) {
            exe.printStackTrace();
        }
    }

    /*
     * multiplication
     *
     * this method, similar to the two preceding, takes in a reference to a matrix
     * object. It performs the multiplication with this object as operand 1 and
     * the parameter matrix as operand 2
     *
     * parameters:
     *   rhs: stores reference to a matrix object passed in
     *
     * return:
     *   void, returns nothing.
     */
    public void multiplication(Matrix rhs) {

        try {

            /* only if # columns in 1st matrix is equal to # rows in 2nd matrix */
            if (col == rhs.row) {

                /* creating new matrix */
                int[][] newMatrix = new int[row][rhs.col];

                /* Traverse through and create new matrix */
                for (int i = 0; i < row; i++) {
                    for (int j = 0; j < rhs.col; j++) {
                        for (int k = 0; k < col; k++) {
                            newMatrix[i][j] += this.matrix[i][k] * rhs.matrix[k][j];
                        }
                    }
                }

                /* assigning new matrix; Garbage Collection :) */
                this.matrix = newMatrix;
                this.col = rhs.col;

            } else {
                throw new IllegalArgumentException("Illegal param list");
            }

        } catch (IllegalArgumentException exe) {
            exe.printStackTrace();
        }
    }

    /*
     * print()
     *
     * This method prints a matrix to console out
     *
     * parameters:
     *   none
     *
     * return:
     *   none
     */
    public void print() {
        for (int i = 0; i < row; i++) {
            for (int j = 0; j < col; j++) {
                System.out.printf("%5d", matrix[i][j]);
            }

            System.out.println();
        }
    }

    /*
    * testAdd()
    *
    * method takes this.matrix as op1 and rhs as op2 and performs addtion,
    * storing result in this.matrix
    *
    * parameters:
    *   Matrix: stores reference to matrix object
    *
    * return:
    *   return nothing
     */
    public void testAdd(Matrix rhs) {
        System.out.println("Matrix 0:");
        print();
        System.out.println("Matrix 1:");
        rhs.print();

        this.addition(rhs);

        System.out.println("New Added Matrix:");
        print();
    }

    /*
    * testSub()
    *
    * method takes this.matrix as op1 and rhs as op2 and performs subtraction,
    * storing result in this.matrix
    *
    * parameters:
    *  Matrix: stores reference to matrix object
    *
    * return:
    *   returns nothing
     */
    public void testSub(Matrix rhs) {
        System.out.println("Matrix 0:");
        print();
        System.out.println("Matrix 1:");
        rhs.print();

        this.subtraction(rhs);

        System.out.println("New Subtracted Matrix:");
        print();
    }

    /*
     * testMult()
     *
     * method takes this.matrix as op1 and rhs as op2 and performs multiplication,
     * storing result in this.matrix
     *
     * parameters:
     *  Matrix: stores reference to matrix object
     *
     * return:
     *  returns nothing
     */
    public void testMult(Matrix rhs) {
        System.out.println("Matrix 0:");
        print();
        System.out.println("Matrix 1:");
        rhs.print();

        this.multiplication(rhs);

        System.out.println("New Product Matrix:");
        print();
    }
}
