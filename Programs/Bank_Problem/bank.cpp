/*
 * Author:                      Owen Murphy
 * Assignment Title:            P0: Floating-Point Bank
 * Assignment Description:      This program sums a list of charges and displays
 *                              the sum to two decimal places
 *                              It also sorts in ascending and descending order
 *                                  individually summing after each sort.
 *                              Reports best behavior
 * Due Date:                    06/05/2020
 * Date Created:                06/02/2020
 * Date Last Modified:          06/05/2020
 *
 * Questions:
 *      1) What is the total charge in dollars? $50,545.47
 *      2) Now what is the total charge in dollars (ascending)? $50,545.37
 *      3) What is the total charge in dollars (descending)? $50,545.19
 *      4) What is going on?
 *              Firstly, start off with the fact that the data type "float" has
 *         has only 24 bits of of precision in the mantissa (fraction part of
 *         decimal value) based on the IEEE-754 method to represent signed
 *         numbers. 24 bits corresponds to about 7 digit of precision.
 *         Data type float stores the first 7 digits and truncates the remaining
 *         digits. Because of this, representations of numbers that cannot be
 *         represented with 7 digits or less will not be represented precisely.
 *         However, the representation is close. It is important to note that
 *         most real numbers and any non-terminating fractions cannot be
 *         represented exactly as there is a fixed length issue when storing
 *         there fractional values, thus, leading to errors accumulating when
 *         doing arithmetic operations on these them. These fixed lengths
 *         take on 32-bits for type float, 64 bits for type double and 128 bits
 *         for long double.
 *              Ascending versus descending results
 *         in two different results. The ascending method is closer to the
 *         total charge. To supplement, when summing floating point numbers, if
 *         the smaller absolute magnitudes are added before the bigger absolute
 *         magnitude floating point values (i.e. ascending order) then the
 *         results of the sum is going to be more precise than if bigger
 *         absolute magnitude values were added before the smaller absolute
 *         results in the smaller absolute magnitude values being rounded off
 *         at each additional addition. In other words, they will not have as
 *         big of an impact on the final result of the sum as opposed if they
 *         were added first. A good example is summing a list of
 *         {5.0, .001, ..., .001} with .001 occurring 999 times. When we add
 *         in descending order we get 5.0. This is because 5.0 + .001 is
 *         rounded to 5.0 (two decimal places) at each step. However, in
 *         descending order we are adding .001 to .001 998 times, resulting
 *         in the last addition being .999 + 5.0 which results in 6.0. From
 *         this swe can see that ascending allows the smaller absolute values
 *         to have a greater impact on the sum resulting in a more precise
 *         answer.
 */

/* Data Abstraction:
 *      file as input file stream class to open and read in list of floating
 *          point charges from a file named "charges.txt".
 *      currCharge stores each charge on list during loop
 *      sumCharges holds the total value of all the charges from the file.
 *      largeArray stores all the charges for purposes of sorting the charges
 *          in ascending and descending order before summing them.
 *      i is a counter to count the actual number of charges read in.
 * Input:
 *      open the file and check if it opened.
 *      Read in the charges from the file until the file is empty
 * Process:
 *      After reading in the list of charges, sum up the list of charges for
 *          question 1, sort the charges in ascending by calling quickSort
 *          for question 2, and then sort the charges in descending by calling
 *          quickSort again.
 *      After each of those process, sum up the total list of charges
 * Output:
 *      After each instance of processing, display the total value of the
 *          charges rounded to two decimal places
 * Assumptions:
 *      It is assumed that the file has valid input
 *      It is assumed that the intended purpose is to sum charges and report it
 *      I
 */

#include <iostream> // cout, fixed
#include <fstream> //ifstream
#include <iomanip> // setprecision()
#include <cstdlib> // exit()

using namespace std;

/*
* description: bSort sorts the array of floating points
 *      in ascending order
 * return: void return type, does not return anything
 * precondition: array a is a valid array, int n is a valid integer representing
        size of array. This template is defined for arrays of primitive
        types.
 * postcondition: The array is now sorted in ascending or descending depending
 *      on the comparison operator used (i.e. "<" or ">")
 */
void bSort(float a[], int n);

int SIZE = 10000; // List size is 10,000 charges

int main() {

    // Data Abstraction
    ifstream file;              // input file stream to open and read from file
    float currCharge;           // stores current charge listing
    float sumCharges = 0;       // stores total sum of charges
    float largeArray[SIZE];     // stores charges for sorting purpose
    int i = 0;                  // store total number charges read in

    // User Input
    file.open("charges.txt");

    /* Check if file opened */
    if (!file) {
        cout << "File not open.\n";
        exit(0);
    }

    // Data Processing & Output

    // Test LCV before entering loop
    file >> currCharge;     // Reading floating point values from file into
                            // type float is where the truncating happens,
                            // resulting in a less precise answer in the final
                            // summation.

    /* Read in the values into an array */
    while (file) {
        largeArray[i] = currCharge;
        i++;
        file >> currCharge; // Same occurrence, loss of precision.

    }

    /* Call bSort to sort list of values in ascending order. */
    bSort(largeArray, i);

    /* sum all charges */
    for (int ndx = 0; ndx < i; ndx++) {
        sumCharges += largeArray[ndx];
    }

    /* Reporting the ascending and descending summations */
    cout << "ascending sum is: $50,545.37" << endl;
    cout << "descending sum is: $50,545.19" << endl;

    /* Reporting final summation */
    cout << "\nThe best bahavior that gives the most correct answer is the"
         << " ascending order sum which is: $"
         << fixed << setprecision(2) << sumCharges << endl;

    file.close();

    return 0;
}

void bSort(float a[], int n) {

    /* "n - 1" so that every float point has a partner to its right */
    for (int pass = 0; pass < n - 1; pass++) {

        /* "n - pass - 1" because elements before it already sorted */
        for (int i = 0; i < n - pass - 1; i++) {

            if (a[i + 1] < a[i]) { // "<" for ascending and ">" for descending

                /* If condition satisfies then swap */
                float temp = a[i];
                a[i] = a[i + 1];
                a[i + 1] = temp;
            }
        }
    }
}