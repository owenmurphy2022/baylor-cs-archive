/*
 * file: driver-proj1.cpp
 * author: Owen Murphy
 * course: CSI 3334
 * assignment: program 1
 * due date: June 11, 2020
 * version 1
 *
 * This files is the implementation of the the maze solver
 */

#include <iostream>
#include "location-proj1.h"
#include "stack-proj1.h"
#include "maze-proj1.h"

using namespace std;

/*
 * main
 *  parameters:
 *      argc -- the number of arguments from the command line
 *      argv -- the command line argument values
 *  return value: 0 ( indicating a successful run )
 *
 * This main functions read in from standard input that contains all the
 * valid locations of a maze, beg, and end location of the maze, store it on
 * a maze object. The we push the starting location on the the stack indicating
 * this is our start point in the maze. If start == end locations, we are done.
 * Otherwise, we continue search every direction pushing and popping locations
 * on and off the stack until either endLoc is reached or the stack is empty,
 * indicating now location found. We then display if location found or not
 */
int main (int argc, char **argv ) {

    // Data Abstraction
    Location m, neighbor;       // m is copy, neighbor is neighbor
    Maze maze;                  // stores all valid loc's and end & beg loc
    LocationStack stack;        // will store path from beg->end
    bool pathExists = false;    // set if path exists, o.w. cleared
                                // indicates no path exists

    /* read in all the valid locations, endLoc, and begLoc */
    cin >> maze;

    /* Begin iteration of neighbors for start location */
    maze.getStartLocation().iterationBegin();

    /* Start location is the beginning of maze */
    stack.push(maze.getStartLocation());

    /* Base case: begLocation = endLocation */
    if ( maze.isEndLocation(stack.getTop() ) ) {
        pathExists = true;
    }

    /* Continue searching the end location. If the no path exists then the
       stack will be empty and condition forces exit from loop
     * 2nd condition forces exit from loop if there is a path from beg to end */
    while ( !stack.isEmpty() && !maze.isEndLocation( stack.getTop() ) ) {

        /* checks if the current location has any neighbors to search for,
           if it does, then else branch is executed, else, the top of stack is
           popped bc no more neighbors left to check */
        if (stack.getTop().iterationDone()) {
            stack.pop();
        }

        /* There exist 1 or more neighbors left to check */
        else {
            /* this is modifiable copy of top of stack */
            m = stack.getTop();

            /* this produces a neighbor next to current location on stack */
            neighbor = m.iterationCurrent();

            /* pops the unmodifiable copy */
            stack.pop();

            /* advances the next direction to check for neighbors */
            m.iterationAdvance();

            /* put the new modified copy back on stack */
            stack.push(m);

            /* checks if neighbor is a valid location, if it is, it pushes it on
               the stack, else we do nothing */
            if ((maze.isValidLocation(neighbor) && !stack.isOn(neighbor))) {
                neighbor.iterationBegin();
                stack.push(neighbor);
            }

            // implied if indicates that the neighbor is not a valid location
        }

        /* If path exists from begLoc to endLoc, then we set path exists to
           true. This bool will allow us to control output */
        if ( !stack.isEmpty() && maze.isEndLocation(stack.getTop() )) {
            pathExists = true;
        }

    }


    /* Prints whether a path exists or not, if so, print stack from top->bot
       else indicate no path */
    if ( pathExists ) {
        cout << "Solution found\n";
        cout << stack << endl;
    } else {
        cout << "No solution\n";
    }

    return 0;
}