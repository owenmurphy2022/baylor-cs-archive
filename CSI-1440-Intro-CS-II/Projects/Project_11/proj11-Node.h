//
// Created by Owen Murphy on 4/30/20.
//

#ifndef PROJECT_11_PROJ11_NODE_H
#define PROJECT_11_PROJ11_NODE_H

#include <cstdlib>

template <class T>
class Node
{
public:
    T data;
    Node<T> *next;
    Node(T e)
    {
        data = e;
        next = NULL;
    }

    ~Node() {
        delete next;
    }
};

#endif //PROJECT_11_PROJ11_NODE_H
