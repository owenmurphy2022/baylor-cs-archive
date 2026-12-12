
#ifndef PROJECT_10_PROJ10_NODE_H
#define PROJECT_10_PROJ10_NODE_H

#include <cstdlib> // NULL

template <class T>
class Node {
public:
    T data;
    Node<T> *next;
    Node(T e) {
        data = e;
        next = NULL;
    }
};

#endif //PROJECT_10_PROJ10_NODE_H
