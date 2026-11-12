//
// Created by Owen Murphy on 2/29/20.
//

#ifndef PROJECT_6_INT_HPP
#define PROJECT_6_INT_HPP

#include <iostream>
#include <ostream>
#include <sstream>
#include <cstring>

using namespace std;

class Int {
public:
    int i;
    Int() { i = 1; }
    void setI(int k) { i = k; }
    int getI() {return i;}
};

class Int2 : public Int {
public:
    int eval;
    void setEval(int i) { eval = i; }
    int getEval() { return eval; }
};
class Int3 {
public:
    int *data, size, capacity;

    Int3() {
        size = 0;
        capacity = 2;
        data = new int[capacity];
    }
    ~Int3() {
        delete [] data;
    }
    void setData(int k) {
        resize();
        data[size] = k;
        size++;
    }
    void resize() {ds
        if (size >= capacity) {
            capacity += 5;
            int *temp = new int[capacity];
            for (int i = 0; i < size; i ++) {
                temp[i] = data[i];
            }
            delete [] data;
            data = temp;
            temp = nullptr;
        }
    }
    string toString() {
        ostringstream os;
        os << "Size: " << size << endl;
        os << "Capacity: " << capacity << endl;
        for (int i = 0; i < size; i++) {
            os << data[i] << " ";
        }
        os << endl;
        return os.str();
    }
};

#endif //PROJECT_6_INT_HPP
