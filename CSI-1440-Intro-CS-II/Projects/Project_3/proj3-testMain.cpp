/*
 * file: proj3-MyString.cpp
 * author: Owen Murphy
 * course: CSI 1440
 * assignment: project 3
 * due date: 02/03/2020
 *
 * date modified: 01/27/2020
 *      - file created
 */
#define _CRT_NO_WARNINGS
#include "proj3-MyString.h"
#include <iostream>

using namespace std;



int main () {

    cout << "Program Started" << endl
         << "NOTE: Destructor used every time program ends because using dynamic memory\n\n";

    cout << "Test the default constructor \"str:\" (test overloaded display)\n";
    MyString str; // testing the default constructor
    cout << str << endl << endl;

    cout << "Test constructor with pointer parameter; \"str1:\" (test \"DisplayState()\")\n";
    MyString str1("Hello"); // Tested the constructor with pointer parameter
    str1.displayState(cout);
    cout << endl;

    cout << "\nTest copy constructor (parameter is str1) str2 is:\n";
    MyString str2(str1); // MyString str2 = str1; // Testing the copy constructor
    cout << str2 << endl;

    cout << "\nTest overloaded \"=\" operator (str3 = str2 = str1)\n";
    MyString str3("Okay");
    cout << "Contents of str3:\n" << str3 << endl;
    str3 = str1 = str2; // Testing the overloaded "=" operator --- It works.
    cout << "Contents of str3 after:\n" << str3 << endl;

    cout << "\nTest overloaded \"==\" operator (str1 == str2)\n";
    bool equal = str1 == str2;
    cout << "boolean value of comparison is: " << equal << endl << endl;

    cout << "\nTest length():\n";
    cout << "Size of str1: " << str1.length() << endl << endl; // Testing the length() function

    cout << "\nTest overloaded \"[]\" operator\n";
    cout << "contents of str1:\n" << str1;
    cout << "index 0 -> " << str1[0] << endl;
    cout << "index 2 -> " << str1[2] << endl;
    cout << "index 4 -> " << str1[4] << endl;
    cout << "index 6 -> " << str1[8] << endl;
    cout << "Changing using subscript notation\n";
    str1[0] = 'B';
    cout << "Contents of str1:\n" << str1 << endl;

    cout << "\nTest overloaded \"+=\" operator\n";
    MyString str4("Hi My name is Owen Murphy, "), str5("What is your name?");
    cout << "\nStr4:\n" << str4;
    cout << "\nStr5:\n" << str5;
    str4 += str5;
    cout << "\nStr4 with str5 appended:\n" << str4 << endl;

    cout << "\nTest overloaded \"+\" operator\n";
    MyString str6;
    cout << "Contents of str6:\n" << str6;
    str6 = str4 + str5;
    cout << "Contents of str6 after:\n" << str6 << endl;

    cout << "\nTesting the \"getline\" function\n";
    MyString str7("Hello");
    cout << "contents of str7:\n" << str7 << endl << "input: ";
    str7.getline(cin);
    cout << str7 << endl;



    return 0;
}