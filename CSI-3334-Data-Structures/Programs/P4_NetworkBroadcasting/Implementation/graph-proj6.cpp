/**
 * file: graph-proj6.cpp
 * author: Owen Murphy
 * course: CSI 3334
 * assignment: Project 6
 * due date: 08/10/2020
 * verson: 1
 *
 * this file contains the implementation of the graph header file
 */

#include "graph-proj6.h"
#include "arrayheap-student-proj6.h"

using namespace std;

void Graph::addEdge(int from, int to, int cost) {
    adjacencyList.at(from).emplace_back(Edge(to,cost));
}

vector<int> Graph::dijkstra(int source) const {

    int size = this->adjacencyList.size();  // stores size bc accessing often

    /* set up table */
    vector<int> distance(size);             // stores dist from source to each v
    list<int> frontier(size);               // stores nodes to be explored at
    vector<bool> visited(size);
    list<int> Q;
    int vertex;
    vector<int> keys;
    bool found;

    /* set each distance to infinity */
    for (int i = 0; i < size; i++) {
        distance.at(i) = this->INFINITE_COST;
        frontier.push_back(i);
        visited.at(i) = false;

        /* add vertices to the queue */
        Q.push_back(i);
    }

    /* dist to src is 0 */
    distance.at(source) = 0;


    /* vist all vertices */
    int ctr = 0;
    while ( !Q.empty() ) {

        /* set the first node to visit to the source vertex */
        if (ctr == 0) {
            vertex = source;
            Q.remove(source);
            ctr++;
        } else {

            /* else find the next node after source is visited */
            found = false;
            for (int i = 0; i < size && !found; i++) {
                if (!visited.at(i)) {
                    for (auto &edge : adjacencyList.at(vertex)) {
                        if (edge.to == i) {
                            found = true;
                            vertex = i;
                        }
                    }
                }
            }

            Q.remove(vertex);
        }

        /* visit each edge and relax if needed */
        for ( auto &edge : adjacencyList.at(vertex) ) {
            if ( distance.at(vertex) + edge.cost < distance.at( edge.to ) ) {
                distance[edge.to] = (distance.at(vertex) + edge.cost);
            }
        }

        /* this vertex has been visited */
        visited.at(vertex) = true;
    }

    return distance;
}

