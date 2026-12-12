/*
 file: main.cpp
 author: Owen Murphy
 assignment title: Galactic Bonding
 assignment description: Need to find # of constellations given the stars
    and all their coordinates.
 due date: November 2, 2020
 date created: October 25, 2020
 date last modified: November 2, 2020
 */

#include "Edge.hpp"
#include "Star.hpp"
#include "disjointSet.hpp"

using namespace std;

/*
 main()
 
 this main function is calculated the number of constellations given a set of stars
 where the set ranges from 0 to 1000. Each Star is given an (x,y) cartesian coordinate,
 R^2. It then calls a various number of functions to help get each star and each
 edge. In addition, it uses disjointSet to calculate the number of constellations
 given each edge in the set of edges calcuated.
 
 parameters:
    argc: holds count of command line arguments
    argv: holds an arraay of the command line arguments
 
 return:
    0 for successful return
 */
int main(int argc, const char ** argv) {
    
    // Data Abstraction
    int numTestCases;       // holds num test cases
    int curTestCase = 1;    // holds current test case
    double D;               // holds max distance D of stars
    disjointSet djS;        // utilize operations like find and Union
    vector<Star> stars;     // holds each star read in
    vector<Edge> edges;     // holds each edge for the graph of stars
    
    
    // User Input
    cin >> numTestCases;    // read in # test cases from std::in
    
    
    // Data Processing & Output
    for (int i = 0; i < numTestCases; i++) {
        
        // read in each star and its (x,y) coordinates, assigning each a unique id
        D = readInStars(cin, stars);
        
        // case that 0 Stars exist, then no constellations exist
        if (stars.size() == 0) {
            cout << "Case " << curTestCase << ": " << 0 << endl;
            
        // if D == 0, we could still have stars in the same constellation by them
        // being duplicates
        } else {
            // retrieve all possible edges n * (n - 1) / 2
            findAllEdges(edges, stars);
            
            // initalize set to the number of stars read ins
            djS.initSet((int)stars.size());
            
            // for each edge we see if edge weight <= 'D', if so, we see if same set,
            // if NOT, then perform union on edges. else do nothing. In addition,
            // do nothing if the edge weight exceeds distance 'D'
            for (Edge edge : edges) {
                if (edge.getWeight() <= D && !djS.isSameSet(edge.getTo(), edge.getFrom())) {
                    djS.unionSet(edge.getTo(), edge.getFrom());
                }
            }

            cout << "Case " << curTestCase << ": " << djS.countSets((int)stars.size()) << endl;
        }

        // clear for next test case
        stars.clear();
        edges.clear();
        curTestCase++;
    }
    return 0;
}
