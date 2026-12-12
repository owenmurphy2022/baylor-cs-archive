

#ifndef PROJECT_11_PROJ11_QUEUE2_H
#define PROJECT_11_PROJ11_QUEUE2_H

#include "proj11-MyVector.h"

template <class T>
class Queue2 : public MyVector<T> {
private:
    int front, rear;
public:
    Queue2();
    void enqueue(T);
    void dqueue(T&);    // bad
};


#endif //PROJECT_11_PROJ11_QUEUE2_H
