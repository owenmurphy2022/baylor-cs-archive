//
// Created by Owen Murphy on 2/24/20.
//

#ifndef PROJECT_6_PROJ6_BUATHLETE_HPP
#define PROJECT_6_PROJ6_BUATHLETE_HPP

#include "proj6-NCAAAthlete.hpp"
#include <string>
#include <ostream> // ostream
#include <sstream> // ostringstream

using namespace std;

enum POSITION {OL, QB, RB, WR, TE, DL, DE, LB, CB, S, K};

class BUAthlete : public NCAAAthlete {
protected:
    int evaluation;
    POSITION bestFit;
public:
    /*
     * setEvaluation(int)
     *
     * Functions sets eval data to parameter passed in
     *
     * Parameters:
     *      none
     *
     * Output:
     *      return: void
     *      reference parameters: none
     *      stream: none
     */
    void setEvaluation(int);

    /*
     * setPosition(POSITION)
     *
     * Function sets the enum POSITION to parameter passed in
     *
     * Parameters:
     *      POSITION: enum type
     *
     * Output:
     *      return: void
     *      reference parameters: none
     *      stream: none
     */
    void setPosition(POSITION);

    /*
     * getEvaluation()
     *
     * function returns the evaluation
     *
     * Parameters:
     *      none
     *
     * Output:
     *      return: integer representing the evaluation
     *      reference parameters: none
     *      stream: none
     */
    int getEvaluation();

    /*
     * getPosition()
     *
     * function returns the enumerated value
     *
     * Parameters:
     *      none
     *
     * Output:
     *      return: POSITION representing the enumerated data type
     *      reference parameters: none
     *      stream: none
     */
    POSITION getPosition();

    /*
     * toString()
     *
     * Function formats output onto a string stream then returns the stream as a string for later output
     *
     * Parameters:
     *      none
     *
     * Output:
     *      return: string representing the formatted output
     *      reference parameters: none
     *      stream: none
     */
    string toString();
};



#endif //PROJECT_6_PROJ6_BUATHLETE_HPP
