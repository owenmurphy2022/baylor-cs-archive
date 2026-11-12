//
// Created by Owen Murphy on 3/24/20.
//

#ifndef LAB_6_PROFARRAY_H
#define LAB_6_PROFARRAY_H

#include "ContainerIfc.h"

class ProfArray : public ContainerIfc {
protected:
    int *data;
    int capacity;
    int used;
public:
    ProfArray();
    ~ProfArray();
    ProfArray(const ProfArray &);
    ProfArray& operator=(const ProfArray &);

    int getUsed();
    bool isEmpty();
    int& operator[](int);
};


#endif //LAB_6_PROFARRAY_H
