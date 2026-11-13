/*
 file: main.cpp
 author: Owen Murphy
 assignment title:
 assignment description:
 due date: October 09, 2020
 date created: October 01, 2020
 date last modified: October 09, 2020
 */

#include "BBST.hpp"

/*
 main()
 
 this function takes a root Node reads in input from standard input
 insert each number from standard input into the BBST. It then calls the
 SELECT function to pick the kth ordered satistic
 
 parameters:
    argc: # of command line arguments
    argv: command line arguments
 
 return:
    0 indicating successfull return
 */
int main(int argc, const char **argv) {
    
    // Data Abstraction
    AVL_Tree avl_tree;      // perform operations on BBST
    Node *root = nullptr;   // root of BBST
    double number;          // holds #'s read from standard input
    int count = 0;          // stores number of nodes created
    string line1;           // stores the first line
    stringstream strStream; // store line on an input buffer
    
    // User Input
    getline(cin, line1);    // get first line of #'s
    
    // Data Processing & Output
    strStream << line1;     // put onto buffer
    
    // process all numbers on buffer and insert into BBST
    while (strStream >> number) {
        count++;
        root = avl_tree.insertNode(root, number);
    }
    
    // read in kth ordered statistic number
    cin >> number;
    
    // output only if ≥ 1 node was read in and kth ordered statistic is in range
    if (count > 0 && number <= count) {
        Node *value = SELECT(root, number);
        cout << value->data << endl;
    }
    
    return 0;
}
