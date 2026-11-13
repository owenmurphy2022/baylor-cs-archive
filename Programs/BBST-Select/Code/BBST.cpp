/*
 file: BBST.cpp
 author: Owen Murphy
 assignment title:
 assignment description:
 due date: October 09, 2020
 date created: October 01, 2020
 date last modified: October 09, 2020
 */

#include "BBST.hpp"

Node *AVL_Tree::createNode(double n) {
    
    // create new node
    Node *node = new Node;
    
    // assign key
    node->data = n;
    
    // left & right are null
    node->left = node->right = nullptr;
    
    // node subtrees initially
    node->leftCount = 0;
    node->rightCount = 0;
    
    return node;
}

Node *AVL_Tree::insertNode(Node *n, double k) {
    
    // case that the pointer is null, create a new one and return it
    if (n == nullptr) {
        n = createNode(k);
        return n;
    }
    
    // recursively insert the node at the left child until left child is null
    else if (k < n->data) {
        n->left = insertNode(n->left, k);
        n->leftCount++;
        
        // balance the binary search tree
        n = balance(n);
    }
    
    // recursively insert the node at the right child until right child is null
    else if (k > n->data) {
        n->right = insertNode(n->right, k);
        n->rightCount++;
        
        // balance the binary search tree
        n = balance(n);
    }
    
    return n;
}

int AVL_Tree::height(Node *n) {
    
    // initialize tree height
    int treeH = 0;
    
    // if node is null, height returns 0
    if (n != nullptr) {
        
        // find the max of the left & right heights of subtrees
        int left_height = height(n->left);
        int right_height = height(n->right);
        int max = std::max(left_height, right_height);
        
        // represents node at current position
        treeH = max + 1;
    }
    
    return treeH;
    
}

int AVL_Tree::diff(Node *n) {
    
    // caclulate left & right heights of tree and return difference
    int left_height = height(n->left);
    int right_height = height(n->right);
    return left_height - right_height;
}

Node *AVL_Tree::balance(Node *n) {
    int diff = this->diff(n);
    
    // left side of subtree
    if (diff > 1) {
        
        // perform left-left rotation
        if (this->diff(n->left) > 0) {
            n = left_left(n);
        }
        
        // perform left-right rotation
        else {
            n = left_right(n);
        }
    }
    
    // right side of subtree
    else if (diff < -1) {
        
        // perform right-left
        if (this->diff(n->right) > 0) {
            n = right_left(n);
        }
        
        // perform right-right
        else {
            n = right_right(n);
        }
    }
    
    return n;
}


Node *AVL_Tree::left_left(Node *n) {
    
    // assign temp to left node
    Node *temp = n->left;
    
    // assign temp right to root node
    n->left = temp->right;
    
    // if left is not empty -> update root node's left count to its leftNode->left count
    if (n->left != nullptr) {
        n->leftCount = n->left->leftCount + n->left->rightCount + 1;
    }
    
    // if left child is empty, then left Count is zero
    else {
        n->leftCount = 0;
    }
    
    // make temp be root node
    temp->right = n;
    
    // update right count of root node
    temp->rightCount = temp->right->rightCount + temp->right->leftCount + 1;
    return temp;
    
}

Node *AVL_Tree::right_right(Node *n) {
    
    // create temp to point to right child of root
    Node *temp = n->right;
    
    // assign root nodes right pointer to right child's left child node
    n->right = temp->left;
    
    // update the right count if right child is not null
    if (n->right != nullptr) {
        n->rightCount = n->right->leftCount + n->right->rightCount + 1;
    }
    
    // else right child is null and rightCount = 0
    else {
        n->rightCount = 0;
    }
    
    // rootNode := right child node
    temp->left = n;
    
    
    // update the new root left count
    temp->leftCount = temp->left->leftCount +temp->left->rightCount + 1;
    
    // return root node
    return temp;
}

Node *AVL_Tree::right_left(Node *n) {
    
    // perform left-left and right-right rotations for a complete right-left rotation
    Node *temp = n->right;
    n->right = left_left(temp);
    return right_right(n);
}

Node *AVL_Tree::left_right(Node *n) {
    
    // perform right-right & left-left rotations for a complete right-left rotation
    Node *temp = n->left;
    n->left = right_right(temp);
    return left_left(n);
}

Node* SELECT(Node *n, int k) {
    
    // if node is null, there is no ordered statistic
    if (n == nullptr) {
        return nullptr;
    }
    
    // c is the value of current node
    int c = n->leftCount + 1;
    
    // if same, return the node
    if (c == k) {
        return n;
    }
    
    // search left subtree if kth ordered statistic is lower
    if (c > k) {
        return SELECT(n->left, k);
    }
    
    // search left subtree if kth ordered statistic is higher
    return SELECT(n->right, k);
}
