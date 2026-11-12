//
// Created by Owen Murphy on 4/30/20.
//

#ifndef PROJECT_11_PROJ11_MYLIST_H
#define PROJECT_11_PROJ11_MYLIST_H

#include "proj11-ContainerIfc.h"
#include "proj11-Node.h"

template <class T>
class MyList : public ContainerIfc <T> {
public:
    MyList();
    ~MyList();
    MyList(const MyList&);
    MyList <T>& operator =(const MyList&);
    MyList <T>& pushFront(T);
    MyList <T>& pushBack(T);
    MyList <T>& popFront(T&);   // bad
    MyList <T>& popBack(T&);    // bad
    int getSize();
    bool isEmpty();
    T front();                  // bad
    T back();                   // bad
    T& operator [](int);        // bad

private:
    Node<T> *head;
    Node<T> *tail;
};




#endif //PROJECT_11_PROJ11_MYLIST_H
