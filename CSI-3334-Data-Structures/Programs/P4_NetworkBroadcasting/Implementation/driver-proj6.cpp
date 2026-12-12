/**
 * file: driver-proj6.cpp
 * author: Owen Murphy
 * course: CSI 3334
 * assignment: Project 6
 * due date: 08/10/2020
 * verson: 1
 *
 * This file contains the process for which to read in input from the use and
 * find a shortest path from source to every other vertex if a path exists.
 * In the case that a path does not exist, then the output indicates this.
 */

#include <iostream>
#include "arrayheap-student-proj6.h"
#include "graph-proj6.h"
#include <vector>
#include <list>
#include <map>

using namespace std;

/* main
 *  parameters:
 *      argc -- the number of arguments from the command line
 *      argv -- the command line argument values
 *  return value: 0 (indicating a successful run)
 *
 *  argc is the argument Count. It is the number of args passed into the
 *      program from command line, including the name of program.
 *
 *  argv is the listing of all the arguments.
 *
 *  the main is the solver for the program. Puts all the nodes read from input
 *  into a directed graph. Calls dikjstra's algorithm to find the shortest path
 *  from all the server nodes. If no path exists, output will indicate this. If
 *  1 path exists, then that server is outputted. If n servers n > 1 is equal for
 *  shortest path, n servers will be printeed.
 */
int main (int argc, char **argv) {

    // Data Abstraction
    int v;                      // stores n connnects
    int ctr = 0;                // ctr for various purposes
    string link1, link2;        // stores node 1 and 2 for a connection from input
    vector<string> link1Vector; // stores all node 1 in connection
    vector<string> link2Vector; // stores all node 2 in connection
    vector<int> costVector;     // stores all costs
    map<string, int> nodeMap;   // stores a mapping to unique integer vertices
    vector<int> srcFrom;        // see srcTo descrip
    vector<string> srcTo;       // srcFrom & scrTo are essentially a map
    map<string, int>::iterator it; // iterate through map
    int cost;                   // store cost read from input file
    size_t foundStr;            // store position where letter is found in string


    // User Input

    /* read in number of edges */
    cin >> v;

    /* read in input file into vectors for manipulating of data */
    for (int i = 0; i < v; i++) {
        cin >> link1 >> link2;
        cin >> cost;

        link1Vector.push_back(link1);
        link2Vector.push_back(link2);
        costVector.push_back(cost);
    }

    /* iterate the number of edges */
    ctr = 0;
    for (int i = 0; i < v; i++) {

        /* set up map to each unique vertex */
        it = nodeMap.find(link1Vector.at(i));
        if (it == nodeMap.end()) {
            nodeMap.emplace(link1Vector.at(i), ctr);

            /* determine if server, if so map it's given vertex number to itself */
            foundStr = link1Vector.at(i).find('_');
            if (foundStr != string::npos) {
                srcFrom.push_back(ctr);
                srcTo.push_back(link1Vector.at(i));
            }
            ctr++;
        }

        /* set up map to each unique vertex */
        it = nodeMap.find(link2Vector.at(i));
        if (it == nodeMap.end()) {
            nodeMap.emplace(link2Vector.at(i), ctr);

            /* determine if server, if so map it's given vertex number to itself */
            foundStr = link2Vector.at(i).find('_');
            if (foundStr != string::npos) {
                srcFrom.push_back(ctr);
                srcTo.push_back(link2Vector.at(i));
            }

            ctr++;
        }
    }

    /* declare graph with v edges */
    Graph graph(nodeMap.size());

    /* add all the edges */
    for (int i = 0; i < v; i++) {
        graph.addEdge(nodeMap[link1Vector.at(i)], nodeMap[link2Vector.at(i)], costVector.at(i));
    }

    bool exists = true; // stores whether path exists
    int smallestPath = graph.INFINITE_COST; // stores smallest path for comparison
    int pathLength = 0; // stores sum of path
    vector<string> vertices;    // stores nodes in graph for output
    for (int i = 0; i < srcTo.size(); i++) {
        pathLength = 0;

        /* costVector holds shortest paths from src to all other vertices */
        costVector = graph.dijkstra(srcFrom.at(i));

        /* get the sum of all the vertices */
        for (int j : costVector) {
            pathLength += j;

            /* determine if path from src to every other vertex */
            if (j == graph.INFINITE_COST) {
                exists = false;
            }
        }

        /* if a path exists add it to the vector "vertices" for output */
        if (exists) {

            if (pathLength < smallestPath) {
                vertices.clear();
                vertices.push_back(srcTo.at(i));
            } else if (pathLength == smallestPath) {
                vertices.push_back(srcTo.at(i));
            }
        }
    }

    /* output the server(s) for shortest path */
    if (!vertices.empty()) {

        cout << "Total delay: " << smallestPath << "\nBest server(s):\n";

        for (const auto & vertice : vertices) {
            cout << vertice << endl;
        }
    } else {
        cout << "No server can serve the whole network\n";
    }

    return 0;
}