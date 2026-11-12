/*
 * file: proj6-BUAthleteList.hpp
 * author: Owen Murphy
 * course: CSI 1440
 * assignment: project 6
 * due date: 2/24/2020
 *
 * date modified: 2/20/2020
 *      - Created the file
 *
 */

#ifndef PROJECT_6_PROJ6_BUATHLETELIST_HPP
#define PROJECT_6_PROJ6_BUATHLETELIST_HPP

#include "proj6-BUAthlete.hpp"
#include "proj6-NCAAAthlete.hpp"
#include <ostream> // ostream
#include <sstream> // ostringstream
#include <cstring> // string

using namespace std;

class BUAthleteList {
protected:
    BUAthlete *list;
    int capacity;
    int size;

    /*
     * resizeArray
     *
     * This functions resizes the dynamic array if the size is greater than the capacity
     *
     * Parameters:
     *      none
     * Output:
     *      return: none
     *      reference parameters: none
     *      stream: none
     */
    void resizeArray();
public:
    /*
     * BUAthleteList
     *
     * Default constructor sets size = 0, cap = 5, and allocates memory on heap
     *
     * Parameters:
     *      none
     * Output:
     *      return: none
     *      reference parameters: none
     *      stream: none
     */
    BUAthleteList(); // default constructor

    /*
     * BuAthleteList(const BUAthleteList&)
     *
     * Copy constructor, copies values from parameter to instantiated object
     *
     * Parameters:
     *      constant by reference BUAthleteList object
     * Output:
     *      return: none
     *      reference parameters: reference object
     *      stream: none
     */
    BUAthleteList(const BUAthleteList&); // copy constructor

    /*
     * ~BUAthleteList()
     *
     * Destructor deallocates memory from heap
     *
     * Parameters:
     *      none
     * Output:
     *      return: none
     *      reference parameters: none
     *      stream: none
     */
    ~BUAthleteList(); // destructor

    /*
     * operator=(const BUAthleteList&)
     *
     * overloaded assignment operator sets all values of object to passed in parameter and returns a reference object
     *
     * Parameters:
     *      constant by reference BUAthleteList
     * Output:
     *      return: BUAthleteList by reference
     *      reference parameters:   BUAthleteList by reference
     *      stream: none
     */
    BUAthleteList& operator=(const BUAthleteList&); // overloaded assignment operator

    /*
     * addNCAAAthlete(int ID, string name, string LOI, string school)
     *
     * This function adds values passed in to the object protected data members
     *
     * Parameters:
     *      int id, string name, string loi, string school
     * Output:
     *      return: void return type
     *      reference parameters: none
     *      stream: none
     */
    void addNCAAAthlete(int ID, string name, string LOI, string school);

    /*
    * setBUInfo(int index, POSITION pos, int eval)
    *
    * Function sets bu info at index if it is a valid index
    *
    * Parameters:
     *      int index, enum posion, int
    *
    * Output:
    *      return: void return type
    *      reference parameters: none
    *      stream: none
    */
    void setBUInfo(int index, POSITION pos, int eval);

    /*
     * findById(int id)
     *
     * this uses binary search to find id and returns -1 if not found, else the index which it is located
     *
     * Parameters:
     *      none
     *
     * Output:
     *      return: returns an integer to the index
     *      reference parameters: none
     *      stream: none
     */
    int findById(int id);

    /*
     * sortById()
     *
     * function uses quick sort to sort by id
     *
     * Parameters: none
     *
     * Output:
     *      return: void return type
     *      reference parameters: none
     *      stream: none
     */
    void sortById();

    /*
     * sortByPosition()
     *
     * uses quicksort to sort by position value
     *
     * Parameters: none
     *
     * Output:
     *      return: void return type
     *      reference parameters: none
     *      stream: none
     */
    void sortByPosition();

    /*
     * sortByEvaluation()
     *
     *  uses bubble sort to sort by evaluation
     *
     * Parameters: none
     *
     * Output:
     *      return: void return type
     *      reference parameters: none
     *      stream: none
     */
    void sortByEvaluation();

    /*
     * operator[](int ndx)
     *
     * this function returns a reference to a BUAhlete by reference
     *
     * Parameters: integer
     *
     * Output:
     *      return: a BUAthlete by reference
     *      reference parameters: none
     *      stream: none
     */
    BUAthlete& operator[](int ndx);

    /*
     * toString()
     *
     * function writes lines to a string then returns the string for output
     *
     * Parameters: none
     *
     * Output:
     *      return: string
     *      reference parameters: none
     *      stream: none
     */
    string toString();
};

// Helper function

    /*
    * Partition(BUAthlete *list, int i, int k, string c)
    *
    * Function takes a pivot, say the middle that splits integers greater than on right and integers less than on left
    *
    * Parameters: pointer to BUAthlete, 2 integers, and a c-string
    *
    * Output:
    *      return: integer
    *      reference parameters: none
    *      stream: none
    */
int Partition(BUAthlete *list, int i, int k, string c);

    /*
    * Quicksort(BUAthlete *list, int i, int k, string c)
    *
    * Function calls on partition repeatedly until every partition is correctly done
    *
    * Parameters: pointer to BUAthlete, 2 integers and a c-string
    *
    * Output:
    *      return: void return type
    *      reference parameters: none
    *      stream: none
    */
void Quicksort(BUAthlete *list, int i, int k, string c);

    /*
    * aToI(string)
    *
    * function uses string stream to convert c-string to an integer
    *
    * Parameters: c - string
    *
    * Output:
    *      return: integer
    *      reference parameters: none
    *      stream: none
    */
int aToI(string);


    /*
    * stringToPosInt(string)
    *
    * Function converts ascii representation of enum position to an integer value
    *
    * Parameters: c-string
    *
    * Output:
    *      return: integer
    *      reference parameters: none
    *      stream: none
    */
int stringToPosInt(string);


    /*
    * stringToPositionEnum(string)
    *
    * function takes c-string and puts to a enum position then returns that
    *
    * Parameters: c-string
    *
    * Output:
    *      return: enum POSITION
    *      reference parameters: none
    *      stream: none
    */
POSITION stringToPositionEnum(string);

#endif //PROJECT_6_PROJ6_BUATHLETELIST_HPP
