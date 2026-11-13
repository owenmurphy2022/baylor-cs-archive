/*
 * file: Integer.hpp
 * author: Owen Murphy
 * assignment title: Big Integer Multiplication
 * assignment description: implements the karatsuba algorithm to computer a
 *  multiplication expression.
 * due date: September 11, 2020
 * date created: September 1, 2020
 * date last modified: September 11, 200
 */

#ifndef CODE_INTEGER_HPP
#define CODE_INTEGER_HPP

#include <string> // string, .lenth(),
#include <iostream> // cin, cout
#include <sstream> // stringstream

using namespace std;

class Integer {
private:
    int *num;
    int size;
    int cap;

   /*
    * resize()
    *
    * resize the array if size >= capacity
    *
    * parameters:
    *  none
    *
    * return:
    *  nothing
    */
    void resize();

public:

    /*
     * Integer()
     *
     * default constructor that takes in int as capacity and sets default values
     *
     * parameters:
     *  int: represents the capacity of new array
     *
     * return:
     *  nothing
     */
    explicit Integer(int);

    /*
     * Integer()
     *
     * copy constructor makes a copy of parameter
     *
     * parameters:
     *  Integer *: represents int array to make copy of
     *
     * return:
     *  nothing
     */
    explicit Integer(Integer *);

    /*
     * ~Integer()
     *
     * destructor de-allocates memory
     *
     * parameters:
     *  none
     *
     * return:
     *  nothing
     */
    ~Integer();

    /*
     * print()
     *
     * prints the integer array
     *
     * parameters:
     *  output stream by reference
     *
     * return:
     *  nothing
     */
    void print(ostream &);

    /*
     * getSize()
     *
     * method retrieves size of array
     *
     * parameters:
     *  none
     *
     * return:
     *  int representing the size
     */
    int getSize();

    /*
     * convertToInt()
     *
     * takes in a string representing operand in multiplication and converts to
     * an integer array
     */
    void convertToInt(string);

    /*
     * operator[]()
     *
     * method takes in an int and returns integer at index
     *
     * parameters:
     *  int: represents index of array
     *
     * return:
     *  integer value at index
     */
    int operator[](int);

    /*
     * append()
     *
     * method appends value into array
     *
     * parameters:
     *  int: value to append
     *
     * return:
     *  nothing
     */
    void append(int);

    /*
     * reverse()
     *
     * methods reverse the integer array
     *
     * parameters:
     *  none
     *
     * return:
     *  nothing
     */
    void reverse();

    /*
     * shiftLeft
     *
     * member function shifts the integer array left by the integer amount represented
     *
     * parameters:
     *  int: represents # of times to shift left
     *
     * return:
     *  nothing
     */
    void shiftLeft(int);

    /*
     * padZero()
     *
     * if integer passed in is greater than this->size, then it paddings the int
     * array with the difference amount of leading zeroes
     *
     * parameters:
     *  int: stores size that int should be at
     *
     * return:
     *  nothing
     */
    void padZero(int);
};


/* helper functions */

/*
 * findNonDigit()
 *
 * finds the index of first non digit (i.e. a space or '*' sign) and returns the
 * index
 *
 * parameters:
 *  string: represents the int mult expression
 *
 * return
 *  int representing index of space or '*' sign
 */
int findNonDigit(string);

/*
 * findDigit()
 *
 * takes in string param and find first occurrence of a digit in string
 * and returns that occurrence
 *
 * parameters:
 *  string: represents the string to be parsed
 *
 * return:
 *  index of first occurrence of a digit in string
 */
int findDigit(string);

/*
 * findTwoInt()
 *
 * takes a string representing the multiplication expression and extracts the two
 * operands into their respective values, returns true if the expression results
 * in negative
 *
 * parameters:
 *  Integer *: represents the first operand
 *  Integer *: represents 2nd operand
 *  string: represents the mult expression
 *
 * return:
 *  true if expression results in negative and false o.w.
 */
bool findTwoInt(Integer *, Integer *, string);

/*
 * karatsuba()
 *
 * this MONSTER method takes two Integer classes and produces the product
 * of two integers using the Integer multiplication method along with gauss' trick
 *
 * parameters:
 *  Integer *: pointer to first int
 *  Integer *: pointer to second int
 *
 * return:
 *  Integer pointer representing new Integer class calculated
 */
Integer *karatsuba(Integer *, Integer *);

/*
 * multArrays()
 *
 * method multiplies to arrays together and returns the array of integers
 * and updates the int * parameter to size of new array
 *
 * parameters:
 *  Integer *: pointer to first integer
 *  Integer *: pointer to 2nd int
 *  int *: pointer to size
 *
 * return:
 *  dynamic array representing the product of the integer
 */
Integer *multArrays(Integer *, Integer*);

/*
 * calc3rdMult()
 *
 * method takes 3 Integer arrays and calculates 1 - 2 - 3; 1, 2, and 3 represent
 * the parameters in order
 *
 * parameters:
 *  Integer *: stores 1st in array (1)
 *  Integer *: stores 2nd array    (2)
 *  Integer *: stores 3rd array    (3)
 *
 * return:
 *  int array representing the value of (1) - (2) - (3)
 */
Integer *calc3rdMult(Integer *, Integer *, Integer *);

/*
 * addArray()
 *
 * takes two integer arrays and add them, returning the sum from the function
 *
 * parameters:
 *  Integer *: represents the 1st integer array
 *  Integer *: represents the 2nd integer array
 *
 * return:
 *  integer array representing the sum of the integers passed in
 */
Integer *addArray(Integer *, Integer *);

/*
 * calcFormula()
 *
 * takes in 3 int arrays and shifts the first int left by 2 * n and similarly shifts
 * the 2nd int by n. It then adds ups all the arrays and returns the sum of the
 * arrays
 *
 * parameters:
 *  Integer *: represents ac
 *  Integer *: represents (ad + bc)
 *  Integer *: represents bd
 *  int: represents amount to shift integers to left
 *
 * return:
 *  int array that is the sum of all three ints
 */
Integer *calcFormula(Integer *, Integer *, Integer *, int);

/*
 * getInput()
 *
 * reads in the two integers to be multiplied as a string and returns it
 *
 * parameters:
 *  istream &: input stream to read in input from user
 *  ostream &: output stream to output text to console out
 *
 * return:
 *  string representing multiplication expression
 */
string getInput(istream &, ostream &);

/*
 * subArray
 *
 * method takes in two integer arrays and calculates op1 - op2 and returns the array
 *
 * parameters:
 *  Integer *: represents int array as operand1
 *  Integer *: represents int array as operand2
 *
 * return:
 *  int array representing the difference between the two arrays
 */
Integer *subArray(Integer *, Integer *);

/*
 * getArray()
 *
 * takes two integers and returns the array ranging from 1st index to 2nd idnex
 * passed in of the integer array passed in
 *
 * parameters:
 *  Integer *: stores integer to get half of and return
 *  int: stores beg index of array
 *  int: stores end index of array
 *
 * return:
 *  Integer array corresponding to the array given
 */
Integer *getArray(Integer *, int, int);

#endif //CODE_INTEGER_HPP
