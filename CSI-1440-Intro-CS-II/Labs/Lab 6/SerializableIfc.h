//
// Created by Owen Murphy on 3/24/20.
//

#ifndef LAB_6_SERIALIZABLEIFC_H
#define LAB_6_SERIALIZABLEIFC_H

#include <iostream>

using namespace std;

class SerializableIfc {
public:
    virtual void writeObject(ostream &) = 0;
    virtual void readObject(istream &) = 0;
};


#endif //LAB_6_SERIALIZABLEIFC_H
