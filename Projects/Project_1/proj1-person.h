/**
 * file: proj1-person.h
 * author: Owen Murphy
 * course: CSI 1440
 * assignment: project 1
 * due date: 1/20/2020
 *
 * date modified: 1/16/2020
 *      - file created
 *      - created the function declarations
 */

#ifndef PROJECT_1_PROJ1_PERSON_H
#define PROJECT_1_PROJ1_PERSON_H

#include <string> // string
#include <iostream>
#include <sstream>


using namespace std;

struct Person {
    string name;
    int age;
};

/**
 * getAPersonFromStream
 *
 * this function retrieves a person record from the given stream.
 *
 * Parameters:
 *      istream &: the stream containing the Person record from the given stream.
 *      Person *: where the function stores the Person record
 * Output:
 *      return: the stream when done
 */
 istream &getAPersonFromStream(istream &, Person *);

 /**
  * sortPersonArrayByAge
  *
  * this function sorts an array of Person * by age in ascending order using the selection sort algorithm
  *
  * Parameters:
  *     Person **: the array of Person * to be sorted
  *     int: the number of Person * being sorted
  *
  * Output:
  *     none
  */
  void sortPersonArrayByAge(Person **, int);

  /**
   * sortPersonArrayByName
   *
   * This function sorts an array of Person * by name in ascending order using the bubble sort algorithm
   *
   * Parameters:
   *    Person **: the array of Person * to be sorted
   *    int: the number of Person * being stored
   *
   * Output:
   *    none
   */
void sortPersonArrayByName(Person **, int);

/**
 * findAPerson
 *
 * this function will find a person within a Person * array by name using the linear search algorithm
 *
 * Parameters:
 *      Person **: the Person * array to search
 *      int: the number oof Person * in the array
 *      string: the name to search
 *
 * Output:
 *      return: a pointer to the found Person or nullptr is not found
 */
 Person *findAPerson(Person **, int, string);

 /**
  * displayAPerson
  *
  * This function will write a Person to the given stream in the format:
  *     name
  *     age
  *
  * Parameters:
  *     ostream &: the output stream
  *     const Person *: the Person to write
  *
  * Output:
  *     none
  */
 void displayAPerson(ostream &, const Person *);



#endif //PROJECT_1_PROJ1_PERSON_H
