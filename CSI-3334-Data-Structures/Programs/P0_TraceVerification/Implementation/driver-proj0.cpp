/**
 * file: driver-proj0.cpp
 * author: Owen Murphy
 * course: CSI 3334
 * assignment: Project 0
 * due date: 06/10/2020
 * verson: 1
 *
 * This file contains the implementation algorithm for trace verifications
 *      calling using the stack data structure from the standard template
 *      library. Push and pop things onto and off the stack, respectively,
 *      return depth of callings, and report invalid returns.
 */

#include <iostream>
#include <string>
#include <stack>
#include <sstream>

using namespace std;

/* main
 *  parameters:
 *      argc -- the number of arguments from the command line
 *      argv -- the command line argument values
 *  return value: 0 (indicating a successful run)
 *
 *  argc is the argument Count. It is the number of args passed into the
 *      program from command line, including the name of program.
 *
 *  argv is the listing of all the arguments.
 */
int main(int argc, char **argv) {
    string line;
    bool flag = false;       // if flag is set, there was an error caught before
                             // finished reading input. Allows to exit loop

    // the callStack is used for storing the names of functions that have been
    // called and not yet returned
    stack<string> callStack;

    // Each time we go through this while loop, we read a line of input.
    // The function getline() returns a reference to cin, which is checked by
    // the while condition.  If cin has reached the end of the file, it will
    // return false and the loop will exit.  Otherwise, it will return true and
    // the loop will continue.

    /* size_t is an alias for unsigned integer and represents size
       of object in bytes returned by "sizeof operator" */
    size_t lineNumber = 0;
    size_t maximumDepth = 0;

    /* getline() returns a reference to istream. Used for chaining output and
       also check for valid input */
    while (getline(cin, line) && !flag) {
        lineNumber++;


        string command;                 // stores return or call
        string funcName;                // Stores name of function
        istringstream strStream(line);  // stores line in stream to read into
                                        // command and function, respectively

        /* read line into their respective names */
        strStream >> command >> funcName;


        if ( command == "call" ) {

            /* Push funcName on stack if the command is call */
            callStack.push(funcName);

            /* keep track of maximum depth using size() method on stack */
            if ( callStack.size() > maximumDepth ) {
                maximumDepth = callStack.size();
            }
        }

        /* assumed command is "return" if prior condition does not execute
         * executes if the stack is empty */
        else if ( callStack.empty() ) {

            /* no function to return, report error, Stack trace,
               and exit loop */
            cout << "Invalid trace at line " << lineNumber << endl
                 << "Returning from " << funcName
                 << " but no functions are currently being called\n";

            /* Report Stack trace */
            cout << "Stack trace\n";
            while ( !callStack.empty() ) {
                cout << callStack.top() << endl;
                callStack.pop();
            }

            /* Set flag to exit loop because of error */
            flag = true;
        }

        /* Executes if return function is not at top of stack */
        else if ( funcName != callStack.top() ) {

            /* function is not at top of stack report error */
            cout << "Invalid trace at line " << lineNumber << endl
                 << "Returning from " << funcName << " instead of "
                 << callStack.top() << endl;

            /* Report Stack trace */
            cout << "Stack trace\n";
            while ( !callStack.empty() ) {
                cout << callStack.top() << endl;
                callStack.pop();
            }

            /* Set flag to exit loop because of error */
            flag = true;
        }

        /* executes if the return function is at top of stack */
        else if ( funcName == callStack.top() ) {

            /* take top function of the stack */
            callStack.pop();
        }

    }

    /* Report valid trace if depth if stack is empty and no error occurred */
    if ( !flag && callStack.empty() ) {
        cout << "Valid trace\n"
             << "Maximum call depth was " << maximumDepth << endl;
    }

    /* Report invalid trace if stack is not empty and no error occurred during
       processing */
    if ( !flag && !callStack.empty() ) {
        cout << "Invalid trace at line " << lineNumber << endl
             << "Not all functions returned\n";

        /* Report Stack trace */
        cout << "Stack trace\n";
        while ( !callStack.empty() ) {
            cout << callStack.top() << endl;
            callStack.pop();
        }
    }

    return 0;
}

