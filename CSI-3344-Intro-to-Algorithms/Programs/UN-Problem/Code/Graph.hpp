/*
 file: Graph.hpp
 author: Owen Murphy
 assignment title: The UN Problem
 assignment description: Given
 due date: October 5, 2020
 date created: September 26, 2020
 date last modified: October 5, 2020
 */

#ifndef Graph_hpp
#define Graph_hpp

#include "Person.hpp"

class Graph {
private:
    
    int n;  // represents # nodes in graph
    
    /* adjacency list for the following:
            * saves memory
            * likely towards a sparse graph
                * average number of person speaks 1.5 languages.
     */
    list<int> *adjacencyList;
    
     
public:
    
    /*
     Graph()
     
     default constructor sets the number of nodes in the graph
     
     paramters:
        int: represents number of people, or nodes
     
     return:
        nothing
     */
    explicit Graph(int n);
    
    /*
     DFS_createStack()
    
     method performs depth first search on all the nodes while putting the nodes
     visited on the stack in reverse order of seeing them.
     
     parameter:
        int: holds source vertex
        bool []: stores visited array for nodes in graph
        stack<int>: stores the nodes put onto stack in reverse order of occurrence.
     
     return:
        nothing
     */
    void DFS_creatStack(int v, bool visited[], stack<int> &stack);
    
    /*
     addEdge()
     
     method adds and edge from first integer to second integer in adjacency list
     
     paramters:
        int: represents the start node
        int: represents the end node
     
     return:
        nothing
     */
    void addEdge(int, int);
    
    /*
     populateGraph()
     
     method takes in a vector of person and populates the directed graph.
     
     parameters:
        vector<Person>: stores the list of people and their attributes
     
     return:
        nothing
     */
    void populateGraph(vector<Person> &);
    
    /*
     graphTranspose()
     
     find the transpose of an adjacency list and return it
     
     paramters:
        none
     
     return:
        Graph representing the tranpose of the this->graph
     */
    Graph graphTranspose(void);
    
    /*
     print()
     
     method for printing the adjacency list
     
     paramters:
        none
     
     return:
        nothing
     */
    void print(void);
    
    /*
     DFS_findCC()
     
     method performs DFS in the traponse of the graph in accordance to order that
     is on the stack, or in reverse order of occurence using DFS initially. It then
     counts the # of nodes in the component and returns it.
     
     parameters:
        int: represents the start vertex
        bool []: represents the visited array of nodes
        int &: represents the number of nodes in the connected component
     
     return:
        integer repesenting the number of nodes in a component.
     */
    void DFS_findCC(int v, bool visited[], int &);
    
    /*
     findSSC()
     
     main subroutine that takes a graph, calls a method to populate the stack,
     and iterates of the stack until empty finding all components of a graph
     
     parameters:
        none
     
     return:
        integer representing the largest component of a graph.
     */
    int findSCC();
};




#endif /* Graph_hpp */
