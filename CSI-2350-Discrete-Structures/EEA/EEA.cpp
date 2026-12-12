/**
 * file: EEA.cpp
 * author: Owen Murphy
 * course: CSI 2350
 * assignment: EEA
 * due data: 03/27/2020
 *
 * date modified: 03/26/2020
 *      - file created
 *      - Algorthm implemented
 */

#include <iostream>

using namespace std;

void extEuclidAlg(int a, int b, int *x, int *y, int *d) {
    int q, r, x1, x2, y1, y2;

    if (b == 0) {
        *d = a, *x = 1, *y = 0;
        return;
    }
    x2 = 1, x1 = 0, y2 = 0, y1 = 1;

    while (b > 0) {

        q = a / b, r = a - q * b;
        *x = x2 - q * x1, *y = y2 - q * y1;
        a = b, b = r;
        x2 = x1, x1 = *x, y2 = y1, y1 = *y;

    }

    *d = a, *x = x2, *y = y2;
}

int main()
{
    // Data Abstraction
    int a, b, d, x, y, x1, y1;

    // User Input
    cout << "Enter positive integers for x and y: ";
    cin >> a >> b;
    cout << a << b << endl;

    /* need a bigger than b when passed into function */
    if (a < b) {
        int temp = a;
        a = b;
        b = temp;
    }

    /* These variables hold the initial values for later output after processed */
    x1 = a;
    y1 = b;

    // Data Processing
    extEuclidAlg(a, b, &x, &y, &d);

    // Output
    if ( d != 1 ) {
        cout << "There does NOT exist a multiplicative inverse mod n.\n\n";
    } else {
        cout << "There does exist a multiplicative inverse mod n.\n\n";
    }


    cout << "The gcd(" << x1 << "," << y1 << ") = " << d << " = " << x << "*" << x1 << " + "
         << y << "*" << y1 << endl;

    return 0;
}

