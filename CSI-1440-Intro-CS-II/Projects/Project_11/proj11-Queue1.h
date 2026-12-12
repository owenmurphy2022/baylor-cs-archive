
#ifndef PROJECT_11_PROJ11_QUEUE1_H
#define PROJECT_11_PROJ11_QUEUE1_H

#include "proj11-MyVector.h"

template <class T>
class Queue1: public MyVector<T> {
public:
    void enqueue (T);
    void dequeue (T&); //bad
};


#endif //PROJECT_11_PROJ11_QUEUE1_H
