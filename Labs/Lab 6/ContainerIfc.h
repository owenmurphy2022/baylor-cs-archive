//
// Created by Owen Murphy on 3/24/20.
//

#ifndef LAB_6_CONTAINERIFC_H
#define LAB_6_CONTAINERIFC_H

#include <string>
#include "SerializableIfc.h"

class ContainerIfc : public SerializableIfc {
public:
    virtual ContainerIfc& pushBack(int) = 0;
    virtual ContainerIfc& popBack(int &) = 0;
    virtual int getUsed() = 0;
    virtual bool isEmpty() = 0;
    virtual int& operator[](int) = 0;
    virtual string toString() = 0;
};

#endif //LAB_6_CONTAINERIFC_H
