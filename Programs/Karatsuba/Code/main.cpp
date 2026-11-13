/*
 * file: main.cpp
 * author: Owen Murphy
 * assignment title: Big Integer Multiplication
 * assignment description: implements the karatsuba algorithm to computer a
 *  multiplication expression.
 * due date: September 11, 2020
 * date created: September 1, 2020
 * date last modified: September 11, 200
 */

#include <iostream>
#include "Integer.hpp"

using namespace std;

/*
 * main()
 *
 * this main method takes in an input string representing a multiplication expression.
 * Converts the string into its to respective integers as arrays. It then calls
 * karatsuba algorithm to compute the expression and prints the product.
 *
 * parameters:
 *  argc: number of command line arguments
 *  argv: list of command line arguments
 */
int main(int argc, char **argv) {

    // Data Abstraction
    string str;                     // holds int multiplication rep as string
    string strTemp;                 // holds temp strings
    auto *num1 = new Integer(5);    // 5 is default size
    auto *num2 = new Integer(5);    // 5 is default size
    Integer *num3 = nullptr;        // stores product of num1, and num2
    int n;                          // holds largest size of either number
    bool neg;                       // true if negative on last expression

    // User Input
    str = getInput(cin, cout);

    neg = findTwoInt(num1, num2, str);

    num1->print(cout);
    num2->print(cout);

    n = max(num1->getSize(), num2->getSize());

    /* padd either one if necessary */
    num1->padZero(n);
    num2->padZero(n);

    /* use karatsuba algorithm to compute expression */
    num3 = karatsuba(num1, num2);

    /* prints '-' sign if product will be negative */
    if (neg) {
        cout << "-";
    }

    num3->print(cout);


    return 0;
}


/*
 * 85397342226735670654635508695465744950348885357651149618796011270677430
 * 44893204848617875072216249073013374895871952806582723184
 */