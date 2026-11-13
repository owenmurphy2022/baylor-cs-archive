/*
 * file: driver-proj5.cpp
 * author: Owen Murphy
 * course: CSI 3334
 * assignment: program 3
 * due date: July  29, 2020
 * version 1
 *
 * This files is the implementation for the batch operating system
 */

#include <iostream>
#include "process-proj5.h"
#include "arrayheap-student-proj5.h"
#include <queue>
#include <iomanip>
#include <vector>

using namespace std;

/*
 * main
 *  parameters:
 *      argc -- # of arguments from command line
 *      argv -- command line argument values
 *  return value: 0 (indicates successful run)
 *
 *  main read in # of Process to run, stores all in a queue. Then it puts the
 *  first processes to run on heap. Next it runs the first process. After
 *  running first process, it reads in the processes that after already started
 *  and inserts into the heap. It runs again. It keeps doing this until all
 *  processes have been run or there are no more processes to run. Finally, it
 *  prints out # of clocks cycles, # of processes run, and # of processes
 *  skipped.
 */
int main (int argv, char ** argc) {

    // Data Abstraction
    queue<Process>     processQueue;        // stores process to be run in order
    ArrayHeap<Process> heap;                // stores & sorts proc's by priority
    vector<int>        startVector;         // stores start time of each process
    int                numStartTimes;       // stores total # start times
    int                procRun = 0;         // used for indexing start times
    int                currentSystemProcess = 0;    // stores system clock
    int                startTime;           // store start process time
    int                IDs;                 // starts numProc skipped
    bool               done = false;        // control condition loop

    /* read in total # processes */
    cin >> numStartTimes;

    /* read in all of the processes into queue */
    for (int i = 0; i < numStartTimes; i++) {

        /* assigning unique id's */
        Process tempProcess(i);

        /* read in start time and the info for process lines */
        cin >> startTime >> tempProcess;

        /* store items in queue and vector */
        processQueue.push(tempProcess);
        startVector.push_back(startTime);
    }

    /* set currentSystemProcess to init start time and read process in heap */
    startTime = startVector.at(0);
    while (numStartTimes != 0 && startTime == startVector.at(procRun)) {

        /* initialize system time to first start time */
        if (procRun == 0) {
            currentSystemProcess = startVector.at(procRun);
        }

        /* store info in heap, pop queue. */
        heap.insert(processQueue.front());
        processQueue.pop();
        procRun++;
        numStartTimes--;
    }

    /* base case, if both are empty we are done */
    if (processQueue.empty() && heap.getNumItems() == 0) {
        done = true;
    }

    IDs = 0;        // stores num of processes skipped
    procRun = 0;    // stores num of processes run
    while (!done) {

        /* case that if both are empty we are done */
        if (processQueue.empty() && heap.getNumItems() == 0) {
            done = true;
        }

        /* if min item on heap can run -> run it */
        if (!done && heap.getMinItem().canComplete(currentSystemProcess)) {

            cout << "running process id " << heap.getMinItem().getId()
                 << " at " << currentSystemProcess << endl;

            /* update system time by required time of process run. */
            currentSystemProcess = heap.getMinItem().run(currentSystemProcess);
            heap.removeMinItem();
            cout << endl;
            procRun++;
        }

        /* if the heap is not empty then skip the min item cuz it can't run */
        else if (!done && heap.getNumItems() != 0){

            cout << "skipping process id " << heap.getMinItem().getId()
                 << " at " << currentSystemProcess << endl;

            /* update system time by 1 for skip */
            currentSystemProcess++;
            heap.removeMinItem();
            IDs++;
        }

        /* store processes that have already started on the heap */
        while (!done && numStartTimes != 0 &&
               startVector.at(processQueue.front().getId())
               <= currentSystemProcess) {

            heap.insert(processQueue.front());
            processQueue.pop();
            numStartTimes--;
        }

        /* condition prevents infinite loop, sets system time to first process
           if heap is empty */
        if(!done && heap.getNumItems() == 0 &&
                startVector.at(processQueue.front().getId()) >
           currentSystemProcess) {

            currentSystemProcess = startVector.at(processQueue.front().getId());
        }
    }

    /* print final results  */
    cout << setw(31) << left << "final clock is" << currentSystemProcess
         << endl;
    cout << setw(31) << left << "number of processes run is" << procRun
         << endl;
    cout << setw(31) << left << "number of processes skipped is" << IDs
         << endl;
    return 0;
}