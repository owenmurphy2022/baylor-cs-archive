#include <iostream>

using namespace std;

int COUNT = 0;

int g(int n) {
    COUNT++;

    int x = g(n - 1);
    if (x > 0) {
        return x + 1;
    } else {
        return 1;
    }
}

int main() {

    cout << "count: " << g(1) << endl;


    return 0;
}