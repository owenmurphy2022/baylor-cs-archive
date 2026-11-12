//
// Created by Owen Murphy on 4/30/20.
//

#ifndef PROJECT_11_PROJ11_QUEUE3_H
#define PROJECT_11_PROJ11_QUEUE3_H

#include "proj11-MyList.h"

template <class T>
class Queue3: public MyList<T> {
public:
    void enqueue(T);
    void dequeue(T&);       // bad
};


#endif //PROJECT_11_PROJ11_QUEUE3_H
