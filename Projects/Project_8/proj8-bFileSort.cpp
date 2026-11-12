/**
 * file: proj8-bFileSort.cpp
 * author: Owen Murphy
 * course: CSI 1440
 * assignment: Project 8
 * due date: 03/26/2020
 *
 * date modified: 03/11/2020
 *      - file created
 *      - thought of algorithms
 *      - learned performance of binary functions such as .read, .seekg, et.c
 * date modified: 03/20/2020
 *      - implemented binary sorting
 * date modified: 03/25/2020
 *      - Re-implemented binary sorting in correct way
 */

#include <iostream>
#include <fstream>

using namespace std;

int main () {

    // Data Abstraction
    int sortedNum = 1, indexInt = 0, userNum = 1; /* sortedNum stores the number read from file, indexInt holds place*/
    bool done = false; /* indicate whether file is sorted */
    fstream file;

    file.open("sortedInts", ios::binary | ios::out | ios:: in);

    /* Check if file is opened */
    if (!file) {
        cerr << "Error, file not open." << endl;
    }

    file.seekg(0, ios::beg); /* goto beginning to start print sorted numbers */

    /* Read and Print sorted Ints, loop stops if no value read in
     * Loop stores number of sorted Ints in file in indexInt */
    file.read( (char*) &sortedNum, sizeof(int));
    while (file) {
        indexInt++;
        cout << sortedNum << " ";
        file.read( (char*) &sortedNum, sizeof(int));
    }
    cout << endl << endl;
    file.clear(); /* need to clear state of file to started reading for comparing */

    cout << "Please enter an integer: ";
    cin >> userNum;
    cout << userNum << endl << endl;

    /* file has at least one integer, take last for comparison */
    if (indexInt > 0) {
        file.seekg(-sizeof(int), ios::end);
        file.read((char *) &sortedNum, sizeof(int));
        file.tellg();
    }

    /* Base case: if user's num is greater or no ints in file then write int
     * else: guaranteed file has at least one int, so write number to be compared to file */
    if ( userNum >= sortedNum || indexInt == 0 ) {
        file.write( (char*) &userNum, sizeof(int));
        done = true;
    } else {
        file.write( (char*) &sortedNum, sizeof(int));
        file.seekg(-sizeof(int), ios::cur);
    }

    while (!done) {

        /* write user's num if file pointer is after first int because already compared and wrote w/ first int */
        if (indexInt == 1 ) {
            file.seekg(0);
            file.write( (char*) &userNum, sizeof(int));
            done = true;
        }

        /* else continue reading in sorted ints for comparison */
        else if (indexInt > 1) {
            file.seekg(2 * -sizeof(int), ios::cur);
            file.read((char *) &sortedNum, sizeof(int));
            file.tellg();
        }

        /* If user's number is greater than and done not equal to true, then write the user's num to file
         * else: write the int read for comparison */
        if (userNum >= sortedNum && !done) {

            file.write( (char*) &userNum, sizeof(int));
            file.tellg();
            done = true;
        } else if (!done){

            file.write((char *) &sortedNum, sizeof(int));
            file.seekg(-sizeof(int), ios::cur);

            file.tellg();
            indexInt--;
        }
    }

    return 0;
}

