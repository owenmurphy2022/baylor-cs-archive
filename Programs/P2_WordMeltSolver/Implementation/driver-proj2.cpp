/*
 * file: driver-proj2.cpp
 * author: Owen Murphy
 * course: CSI 3334
 * assignment: project 2
 * due date: 07-17-2020
 * version 1
 *
 * this file contains the main driver of the program that implements the BFS
 * algorithm
 */

#include <iostream>     // cin, cout
#include "location-proj2.h"
#include "maze-proj2.h"
#include "arrayqueue-student-proj2.h"
#include <map>

using namespace std;    // introducing namespace std

/*
 * main
 *  parameters:
 *      argc -- the number of arguments from the command line
 *      argv -- the command line argument values
 *  return value: 0 ( indicating a successful run )
 *
 *  the driver reads in input to the maze. Takes starting Location of the maze
 *  and produces all neighbor locations of starting location putting the valid
 *  ones in the queue. The front is removed and the process is repeated with
 *  each location put on. Simultaneously, the map is created with each valid
 *  location as the value pair and the location at front of queue as key
 *  pair in map. The driver determines if end loc is on queue. If it is it
 *  prints path, else it no solution.
 */
int main(int argc, char**argv) {

    // Data Abstraction
    Maze        maze;           // hold start, end, & validLoc's
    Location    *outArray;      // store beg->end shortest path for output
    Location    tempFront;      // stores current Loc to produce all neighbors
    Location    neighbor;       // stores neighbor Loc
    Location    startLoc;       // stores startLoc, used for readability
    Location    endLoc;         // stores endLoc
    ArrayQueue <Location>               solver; // STL for implement BFS alg.
    map<Location, Location>             tracer; // stores graph path
    map<Location, Location>::iterator   iter;   // iterate through the map
    bool        found = false;  // condition for print sol or no sol
    bool        notInMap;       // true neighbor is not in map, o.w. false
    int         numLoc = 0;     // stores number of maps instantiated

    // User Input
    /* read in start & end and all valid words */
    cin >> maze;

    /* set the start locations */
    startLoc = maze.getStartLocation();
    solver.add(maze.getStartLocation());

    /* base case is begLoc is our endLoc */
    if (maze.isEndLocation(solver.getFront())) {
        found = true;
    }

    /* loop through all neighbors and create the create the graph w/ map STL */
    while (!maze.isEndLocation(solver.getFront()) && solver.getLength() > 0)  {

        /* set to start producing neighbors */
        tempFront = solver.getFront();
        solver.remove();

        /* Produce all neighbors of the loc from front of queue */
        for (tempFront.iterationBegin(); !tempFront.iterationDone();
                                          tempFront.iterationAdvance()) {

            /* produce neighbor */
            neighbor = tempFront.iterationCurrent();
            iter = tracer.find(neighbor);

            /* test to see if the neighbor has has been set in map */
            notInMap = (iter == tracer.end() &&
                        maze.isValidLocation(neighbor)
                        && !(neighbor == startLoc));

            /* if valid and not in map, add to queue */
            if (maze.isValidLocation(neighbor) && notInMap) {
                solver.add(neighbor);
            }
            /* if neighbor not already in map, add it as key to loc at Qfront */
            if (notInMap) {
                tracer[neighbor] = tempFront;
                numLoc++;
            }
        }

        /* if the queue not empty & front is endLoc found is true */
        if(solver.getLength() > 0 && maze.isEndLocation(solver.getFront())) {
            found = true;
        }
    }

    // Data Processing & Output

    /* if found output the path */
    if (found) {
        cout << "Solution found:\n";

        /* find the endLoc in the map */
        found = false;
        for (iter = tracer.begin(); !found && iter != tracer.end(); ++iter) {

            /* the endLoc is  will be a key in the map */
            if (maze.isEndLocation(iter->first)) {
                endLoc = iter->first;
                found = true;
            }
        }

        /* allocate memory for loc in map */
        outArray = new Location[numLoc + 1];

        /* set iter to endLoc in map */
        iter = tracer.find(endLoc);

        /* init index to access array */
        numLoc = 0;

        /* loop through map until start loc is not found */
        while (!(iter->second == startLoc)) {
            outArray[numLoc++] = iter->first;
            iter = tracer.find(iter->second);
        }

        /* add first and sec Loc to end of array */
        outArray[numLoc++] = iter->first;
        outArray[numLoc] = iter->second;

        /* print array in reverse order, prints beg->end */
        for (int i = numLoc; i >= 0; i--) {
            cout << outArray[i];
            cout << endl;
        }

        /* free memory */
        delete [] outArray;

    } else {
        cout << "No Solution\n";
    }

    return 0;
}