/*
 file: BBST.hpp
 author: Owen Murphy
 assignment title:
 assignment description:
 due date: October 09, 2020
 date created: October 01, 2020
 date last modified: October 09, 2020
 */

#ifndef BBST_hpp
#define BBST_hpp

#include <iostream>     // cout, cin
#include <algorithm>    // max()
#include <string>       // string, getline()
#include <sstream>      // stringstream, operator>>, operator<<

using namespace std;

struct Node {
    double data;        // stores key
    Node *left;         // stores pointer to left node
    Node *right;        // stores pointer to right node
    int leftCount;      // stores # nodes in left subtree
    int rightCount;     // stores # nodes in right subtree
};

class AVL_Tree {
public:
    
    /*
     * description: creates new node, assigns key to value passed in and returns
        the node
     * return: pointer to Node in dynamic memory
     * precondition: parameter is valid type double
     * postcondition: new node created
    */
    Node *  createNode(double);
    
    /*
     * description: traverse binary tree insert in proper place maintaing Binary
        Search Tree properties. In addition, it calls balance to upadate the nodes
     * return:
     * precondition:
     * postcondition:
    */
    Node *  insertNode(Node *, double);
    
    /*
     * description: calculates the height at a particular node
     * return: integer
     * precondition: valid paramter
     * postcondition: height of node is calculated
    */
    int     height(Node *);
    
    /*
     * description: calculates the different heights between two subtrees
     * return: integer
     * precondition: valid parameter
     * postcondition: difference in heights of two subtrees of a node is calculated
    */
    int     diff(Node *);
    
    /*
     * description: call diff to calculate difference of subtrees, then determines
        whether to do a specific rotation
     * return: pointer to Node in dynamic memory
     * precondition: valid parameter
     * postcondition: BST is balanced
    */
    Node *  balance(Node *);
    
    /*
     * description: performs a left left rotation of the tree at the node
     * return: pointer to Node in dynamic memory
     * precondition: valid parameter
     * postcondition: BST at the node is left-left rotated
    */
    Node *  left_left(Node *);
    
    /*
     * description: performs a right-right rotation of the tree at node
     * return: pointer to Node in dynamic memory
     * precondition: valid parameter
     * postcondition: BST is right-right rotated at the node
    */
    Node *  right_right(Node *);
    
    /*
     * description: performs a right-left rotation of the tree at node
     * return: pointer to Node in dynamic memory
     * precondition: valid parameter
     * postcondition: BST is right-left rotated at the node
    */
    Node *  right_left(Node *);
    
    /*
     * description: performs a left-right rotation of the tree at node
     * return: pointer to Node in dynamic memory
     * precondition: valid parameter
     * postcondition: BST is left-right rotated at the node
    */
    Node *  left_right(Node *);
    
};

/*
 * description: find the kth ordered statistic of the BST
 * return: pointer to Node in dynamic memory
 * precondition: valid parameters
 * postcondition: kth ordered statistic with the node is found
*/
Node* SELECT(Node *, int);





#endif /* BBST_hpp */
