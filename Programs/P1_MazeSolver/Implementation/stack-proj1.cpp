/*
 * file: stack-proj1.cpp
 * author: Owen Murphy
 * course: CSI 3334
 * assignment: project 1
 * due date: June 26, 2020
 * version 1
 *
 *
 * file is the implementation of the stack file containing the stack object
 */

#include "stack-proj1.h"

/* LocationStack */
LocationStack::LocationStack(void) {
    this->top = nullptr;
}

LocationStack::~LocationStack() {
    delete this->top;
}

void LocationStack::push(const Location &loc) {

    /* Base case: if stack is empty, we push a new node on */
    if (this->top == nullptr) {
        this->top = new LocationStackNode(loc, nullptr);
    }

    /* Else, we create a new node and point it to the top,  */
    else {
        /* new node at top will point to node below, pointed to by top */
        LocationStackNode *temp = new LocationStackNode(loc, this->top);

        /* set top to new node at top of stack */
        this->top = temp;
    }
}

void LocationStack::pop(void) {

    /* No affect to delete a nullptr but the guard is for safety purposes */
    if ( this->top == nullptr ) {
        // Do nothing because stack is empty
    }

    /* Case where there is one node on the stack */
    else if ( this->top->getNextNode() == nullptr ) {

        /* deletes only item on the stack, trivial case */
        delete this->top;
        this->top = nullptr;
    }

    /* case where this is > 1 node on stack */
    else {
        /* store the node below in temp, set nextNode of the top node to NULL,
           delete the top node, and set top to the new node at top */
        LocationStackNode *temp = this->top;
        this->top = this->top->getNextNode();
        temp->setNextNode(nullptr);
        delete temp;
    }
}

const Location &LocationStack::getTop(void) const {
    return this->top->getLocation();
}


bool LocationStack::isEmpty(void) const {
    return (this->top == nullptr);
}

bool LocationStack::isOn(const Location &loc) const {
    bool found = false;                     // true if loc on stack, o.w. false
    LocationStackNode *temp = this->top;    // temp to traverse stack

    /* Traversing thru stack, determining if the location passed in is on the
       stack */
    found = (loc == temp->getLocation());
    while (!found && temp->getNextNode() != nullptr) {
        temp = temp->getNextNode();
        found = ( loc == temp->getLocation() );
    }
    return found;
}


ostream &operator<<(ostream &os, const LocationStack &s) {
    LocationStackNode *temp, *temp1, *current; // user for traversing up & down

    /* Base case, if one node, then print the location */
    if ( s.top->getNextNode() == nullptr ) {
        os << s.top->getLocation();
    }

    /* > 1 node, we traverse down the stack, reversing the links, and then
       traverse from bottom to top, printing each location as well as reversing
       the links again. Maintaining the stack as we had it at the end*/
    else {
        current = s.top;

        /* Saves location of next location */
        temp1 = current->getNextNode();

        /* the top will be our bottom, pointing to nothing after 1st reverse */
        current->setNextNode(nullptr);

        /* Traverse stack from top->bottom, reversing links of locations */
        while (temp1 != nullptr) {
            temp = current;
            current = temp1;
            temp1 = current->getNextNode();
            current->setNextNode(temp);
        }

        /* 2nd traverse, current points to "top" ( this is used to be bottom )
           so it will point the "top" back to nothing */
        current->setNextNode(nullptr);
        os << current->getLocation();

        /* 2nd Traverse goings bottom->top printing locations and reversing
           links of each location on stack, thus restoring original stack */
        while (temp != nullptr) {
            temp1 = current;
            current = temp;
            temp = current->getNextNode();
            current->setNextNode(temp1);
            os << endl << current->getLocation();
        }
    }

    return os;
}



/* LocationStackNode */
LocationStackNode::LocationStackNode(const Location &loc,
                                     LocationStackNode *next) {
    this->location = loc;
    this->nextNode = next;
}

LocationStackNode::~LocationStackNode() {
    delete this->nextNode;
}

const Location &LocationStackNode::getLocation() const {
    return this->location;
}

LocationStackNode *LocationStackNode::getNextNode() const {
    return this->nextNode;
}

void LocationStackNode::setNextNode(LocationStackNode *next) {
    this->nextNode = next;
}