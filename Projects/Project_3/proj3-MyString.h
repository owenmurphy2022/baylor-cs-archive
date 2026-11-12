/*
 * file: proj3-MyString.h
 * author: Owen Murphy
 * course: CSI 1440
 * assignment: project 3
 * due date: 02/03/2020
 *
 * date modified: 01/27/2020
 *      - file created
 *
 * class and function declarations
 */

#ifndef PROJECT_3_PROJ3_MYSTRING_H
#define PROJECT_3_PROJ3_MYSTRING_H

#include <iostream>
#include <istream> // istream

using namespace std;

class MyString {
public:
    /*
     * MyString
     *
     * This function is the default constructor that is fired off when a new object is declared and assigns values to
     * it
     *
     * Parameters:
     *      no parameters
     *
     * Output:
     *      return: does not return anything
     *      reference parameters none
     *      stream: none
     */
    MyString();

    /*
     * MyString
     *
     * This constructor sets the data to the parameter passes in when the object is instantiated
     *
     * Parameters:
     *      return: does not return anything
     *      reference parameters: none
     *      stream: none
     */
    MyString(const char *);
    /*
     * MyString
     *
     * This destructor disassociates the memory to the pointer in the object
     *
     * Parameters:
     *      return: does no return anything
     *      reference parameters: none
     *      stream: none
     */
    ~MyString();
    /*
     * MyString()
     *
     * This copy constructor makes an object the exact same as the one passed in
     *
     * Parameters:
     *      return: does no return anything
     *      reference parameters: constant MyString referenced
     *      stream: none
     */
    MyString(const MyString&);
    /*
     * MyString& operator=()
     *
     * This overloaded "=" operator makes the object the same as the one passed in
     *
     * Parameters:
     *      return: returns a pass by reference MyString
     *      reference parameters: constant MyString object by reference
     *      stream: none
     */
    MyString& operator=(const MyString&);
    /*
     * bool operator == ()
     *
     * this member function function returns true or false depending on if the objects are equal
     *
     * Parameters:
     *      return: boolean value
     *      reference parameters: const MyString by reference
     *      stream: none
     */
    bool operator == (const MyString&) const;
    /*
     * char& operator[]()
     *
     * this function returns the character at the position index passed in
     *
     * Parameters;
     *      return: returns a character by reference
     *      reference parameters: integer
     *      stream: none
     */
    char& operator[] (int);
    /*
     * void operator +=()
     *
     * Function concatenates two strings and makes it one
     *
     * Parameters:
     *      return: void return type
     *      reference parameters: const MyString by reference
     *      stream: none
     */
    void operator += (const MyString&);
    /*
     * MyString operator +()
     *
     * function concatenates two string and returns the MyString object
     *
     * Parameters:
     *      return: MyString object
     *      reference parameters: const MyString object
     *      stream: none
     */
    MyString operator + (const MyString&) const;
    /*
     * getline()
     *
     * function reads in characters up to the char deliminator and puts it as the string
     *
     * Parameters:
     *      return: void return type
     *      reference parameters: istream and a char data typee
     *      stream: input stream
     */
    void getline(istream&, char delimi = '\n');
    /*
     * length()
     *
     * function returns the size of the string
     *
     * parameters:
     *      return: integer data type
     *      reference parameters: none
     *      stream: none
     */
    int length() const;
    /*
     * displayState()
     *
     * function displays the size, capacity and the character string
     *
     * parameters:
     *      return: void return type
     *      reference parameters; pass by reference output stream
     *      stream: pass by reference output stream
     */
    void displayState(ostream &out);
    /*
     * friend ostream& operator <<()
     *
     * function displays the  size, capacity, and the character string
     *
     * Parameters:
     *      return: pass by reference ostream
     *      reference parameters: pass by reference ostream, pass by reference MyString object
     *      stream: pass by reference ostream
     */
    friend ostream& operator<< (ostream&, MyString&);

private:
    int size;
    int capacity;
    char *data;
};



#endif //PROJECT_3_PROJ3_MYSTRING_H
