/*#include <iostream>

using namespace std;

int main() {
    cout << "Hello World\n";

    return 0;
}*/

/*
 * Author: Owen Murphy
 * Assignment Title: Pascal's Triangle
 * Assignment Description: This program asks the user to enter an integer
 *                         representing the number of rows to calculate
 *                         combinations of each position in each row. The
 *                         combination function to calculate each value of
 *                         pascal's triangle.
 * Due Date: 04/17/2020
 * Date Created: 04/10/2020
 * Date Last Modified: 04/16/2020
 */

/*
 * Data Abstraction:
 *              integer n stores number of rows user would like to output for
 *                      Pascal's triangle
 *              *data stores the combinations of integers up to the halfway
 *                      point of pascal's triangle since the other side is
 *                      a mirror of the first half
 * Input:
 *              The program reads input from the user and assigns it to integer
 *                      n
 * Process:
 *              The calcCombination function is called only if row >= 1.
 *                      The function returns the integer value combination of
 *                      picking k integers from n elements. k = col, n = row
 * Output:
 *              The integer value returned from calcCombination is output in
 *                      Pascal's Triangle format.
 * Assumptions:
 *              It is assumed the user inputs only an integer
 *              It is assumed the user wants the value of combinations in
 *                      Pascal's Triangle format
 */

#include <iostream>
#include <iomanip> //setw() left

using namespace std;


/*
 * description: calculate combination for picking k integers from n integers by
 *              reducing of the fraction so a factorial is not calculated
 * return: double
 * pre: n is greater than zero and k ranges from 0 <= k <= n
 * post: returns the combination of picking k integers from integer n elements
 */
int calcCombination(int n, int k);

int main() {

    // Data Abstraction
    int n, *data, halfWay;

    // User Input
    cout << "Enter positive integer, n, for Pascal's Triangle: ";
    cin >> n;
    cout << n << endl;

    // Data Processing & Output
    //clock_t begin, end;
    //double time_spent;

    //begin = clock();
    for (int row = 0; row < n; row++) {

        /* Generate the indentation before the first integer on each line */
        for (int i = 0; i < (n - row) * 4; i++) {
            cout << ' ';
        }

        halfWay = (row / 2) + 1;
        data = new int[halfWay];

        /* Call combination and output the return value in the desired format */
        for (int col = 0; col <= row; col++) {

            /* Store half the combination of row since other half is mirrored */
            if (col < halfWay) {
                data[col] = calcCombination(row, col);
            }
        }

        /* Print the first half */
        for (int i = 0; i < halfWay; i++) {
            cout << left << setw(8) << data[i];

        }

        /* if row is odd, we decrement halfWay to prevent print middle twice */
        if (row % 2 == 0) {
            halfWay -= 1;
        }

        /* Print the second half */
        for (int i = halfWay - 1; i >= 0; i--) {
            cout << left << setw(8) << data[i];
        }
        delete [] data;

        cout << endl;
    }
    //end = clock();

    //time_spent = (double)(end - begin) / CLOCKS_PER_SEC;

    //cout << "time: " << time_spent << endl;

    return 0;
}

int calcCombination(int n, int k) {

    int num = 1, biggerDenom, finalDenom = 1, n2, k2;
    bool done = false;
    int size = 0, *a;

    /* base case, pick n or zero integers is always one
     * if not then find n - k and set biggerDenom to the max of the two.
     */
    if (k == 0 || n == k) {
        done = true;

    } else {
        biggerDenom = n - k;
        if (k > biggerDenom) {

            /* biggerDenom hold the bigger int of the two numbers */
            int temp = biggerDenom;
            biggerDenom = k;
            k = temp;
        }
    }

    /* k2 holds value for looping zero to n - biggerDenom times */
    k2 = k;

    /* dynamic array *a stores int facts of k for reducing purposes */
    if (k > 1) {
        size = k;
        a = new int[size - 1];
        for (int i = 0; i < size - 1; i++) {
            a[i] = k;
            k--;
        }
    }

    /* n2 holds value of n! to decrement since n might change in value. */
    n2 = n;

    /* If a divisor exists for a numerator then it reduces the fraction */
    for (int i = 0; i < k2 && !done; i++) {
        for (int j = 0; j < size - 1; j++) {
            if (n % a[j] == 0) {
                n /= a[j];
                a[j] = 1;
            }
        }
        num *= n;
        n2--;
        n = n2;
    }

    return num / finalDenom;
}

/*
 * Author: Owen Murphy
 * Assignment Title: Pascal's Triangle
 * Assignment Description: This program asks the user to enter an integer
 *                         representing the number of rows to calculate
 *                         combinations of each position in each row. The
 *                         combination function to calculate each value of
 *                         pascal's triangle.
 * Due Date: 04/17/2020
 * Date Created: 04/10/2020
 * Date Last Modified: 04/16/2020
 */

/*
 * Data Abstraction:
 *              integer n stores number of rows user would like to output for
 *                      Pascal's triangle
 *              *data stores the combinations of integers up to the halfway
 *                      point of pascal's triangle since the other side is
 *                      a mirror of the first half
 * Input:
 *              The program reads input from the user and assigns it to integer
 *                      n
 * Process:
 *              The calcCombination function is called only if row >= 1.
 *                      The function returns the integer value combination of
 *                      picking k integers from n elements. k = col, n = row
 * Output:
 *              The integer value returned from calcCombination is output in
 *                      Pascal's Triangle format.
 * Assumptions:
 *              It is assumed the user inputs only an integer
 *              It is assumed the user wants the value of combinations in
 *                      Pascal's Triangle format
 */

#include <iostream>
#include <iomanip> //setw() left

using namespace std;


/*
 * description: calculate combination for picking k integers from n integers by
 *              reducing of the fraction so a factorial is not calculated
 * return: double
 * pre: n is greater than zero and k ranges from 0 <= k <= n
 * post: returns the combination of picking k integers from integer n elements
 */
int calcCombination(int n, int k);

int main() {

    // Data Abstraction
    int n, *data, halfWay;

    // User Input
    cout << "Enter positive integer, n, for Pascal's Triangle: ";
    cin >> n;
    cout << n << endl;

    // Data Processing & Output
    //clock_t begin, end;
    //double time_spent;

    //begin = clock();
    for (int row = 0; row < n; row++) {

        /* Generate the indentation before the first integer on each line */
        for (int i = 0; i < (n - row) * 4; i++) {
            cout << ' ';
        }

        halfWay = (row / 2) + 1;
        data = new int[halfWay];

        /* Call combination and output the return value in the desired format */
        for (int col = 0; col <= row; col++) {

            /* Store half the combination of row since other half is mirrored */
            if (col < halfWay) {
                data[col] = calcCombination(row, col);
            }
        }

        /* Print the first half */
        for (int i = 0; i < halfWay; i++) {
            cout << left << setw(8) << data[i];

        }

        /* if row is odd, we decrement halfWay to prevent print middle twice */
        if (row % 2 == 0) {
            halfWay -= 1;
        }

        /* Print the second half */
        for (int i = halfWay - 1; i >= 0; i--) {
            cout << left << setw(8) << data[i];
        }
        delete [] data;

        cout << endl;
    }
    //end = clock();

    //time_spent = (double)(end - begin) / CLOCKS_PER_SEC;

    //cout << "time: " << time_spent << endl;

    return 0;
}

int calcCombination(int n, int k) {

    int num = 1, biggerDenom, finalDenom = 1, n2, k2;
    bool done = false;
    int size = 0, *a;

    /* base case, pick n or zero integers is always one
     * if not then find n - k and set biggerDenom to the max of the two.
     */
    if (k == 0 || n == k) {
        done = true;

    } else {
        biggerDenom = n - k;
        if (k > biggerDenom) {

            /* biggerDenom hold the bigger int of the two numbers */
            int temp = biggerDenom;
            biggerDenom = k;
            k = temp;
        }
    }

    /* k2 holds value for looping zero to n - biggerDenom times */
    k2 = k;

    /* dynamic array *a stores int facts of k for reducing purposes */
    if (k > 1) {
        size = k;
        a = new int[size - 1];
        for (int i = 0; i < size - 1; i++) {
            a[i] = k;
            k--;
        }
    }

    /* n2 holds value of n! to decrement since n might change in value. */
    n2 = n;

    /* If a divisor exists for a numerator then it reduces the fraction */
    for (int i = 0; i < k2 && !done; i++) {
        for (int j = 0; j < size - 1; j++) {
            if (n % a[j] == 0) {
                n /= a[j];
                a[j] = 1;
            }
        }
        num *= n;
        n2--;
        n = n2;
    }

    return num / finalDenom;
}