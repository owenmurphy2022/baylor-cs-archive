/*
 file: Graph.cpp
 author: Owen Murphy
 assignment title: The UN Problem
 assignment description: Given
 due date: October 5, 2020
 date created: September 26, 2020
 date last modified: October 5, 2020
 */

#include "Graph.hpp"



Graph::Graph(int n) {
    this->n = n;    // initialize # nodes in graph
    
    // create list of n nodes in adjacency list representation of graph
    this->adjacencyList = new list<int>[this->n];
}


void Graph::addEdge(int u, int v) {
    
    // add directed edge(u,v) to the graph
    this->adjacencyList[u].push_back(v);
}

void Graph::populateGraph(vector<Person> &list) {
    
    // for every person p1
    for (int i = 0; i < this->n - 1; i++) {
        
        // Compare to every other person p2
        for (int j = i + 1; j < this->n; j++) {
            
            // find if p1 -> p2
            int s = (int)list.at(j).getlangUnderstand().size();
            bool done = false;
            for (int k = 0; k < s && !done; k++) {
                if (list.at(j).getlangUnderstand().at(k) == list.at(i).getlangSpeaks()) {
                    done = true;
                    
                    this->addEdge(list.at(i).getID(), list.at(j).getID());
                }
            }
            
            // find p2 -> p1
            s = (int)list.at(i).getlangUnderstand().size();
            done = false;
            for (int k = 0; k < s && !done; k++) {
                if (list.at(i).getlangUnderstand().at(k) == list.at(j).getlangSpeaks()) {
                    done = true;
                    
                    this->addEdge(list.at(j).getID(), list.at(i).getID());
                }
            }
        }
    }
}

Graph Graph::graphTranspose() {
    Graph graphT(this->n);
    
    // iterating over all nodes in graph
    for (int i = 0; i < this->n; i++) {
        
        // iterating over all edges in graph
        list<int>::iterator iter;
        for (iter = this->adjacencyList[i].begin(); iter != this->adjacencyList[i].end(); iter++) {
            
            // adding an edge to the graph in reverse
            graphT.addEdge(*iter, i);
            
        }
    }
    return graphT;
}


void Graph::print() {
    
    // for all nodes
    for (int i = 0; i < this->n; i++) {
        
        // print the node
        cout << i << " -> ";
        
        // for all edges
        list<int>::iterator it;
        for (it = this->adjacencyList[i].begin(); it != this->adjacencyList[i].end(); it++) {
            
            // print the edge
            cout << *it << " -> ";
        }
        cout << "null\n";
    }
}


void Graph::DFS_creatStack(int v, bool visited[], stack<int> &stack) {
    
    // set src vertex to visited
    visited[v] = true;
    
    // recursively search through all the nodes it can reach, i.e. DFS
    list<int>::iterator iter;
    for (iter = this->adjacencyList[v].begin(); iter != adjacencyList[v].end(); iter++) {
        if (!visited[*iter]) {
            DFS_creatStack(*iter, visited, stack);
        }
    }
    
    // placing the vertices on stack in reverse order of occurrence
    stack.push(v);
    
}

void Graph::DFS_findCC(int v, bool visited[], int &num) {
    
    // set src vertex to visited
    visited[v] = true;
    
    // add to the number of vertices in the component
    num = num + 1;
    
    // recursively find all of the nodes the src vertex can reach on the graph transpose
    list<int>::iterator iter;
    for (iter = this->adjacencyList[v].begin(); iter != this->adjacencyList[v].end(); iter++) {
        if (!visited[*iter]) {
            DFS_findCC(*iter, visited, num);
        }
    }
}

int Graph::findSCC() {
    
    // instantiate stack
    stack<int> stack;
    
    // dynamic array of bool visited
    bool *visited = new bool[this->n];
    
    // all nodes are unvisited
    for (int i = 0; i < this->n; i++) {
        visited[i] = false;
    }
    
    // call function to create the stack
    for (int i = 0; i < this->n; i++) {
        if (!visited[i]) {
            DFS_creatStack(i, visited, stack);
        }
    }
    
    // find the transpose of this->graph
    Graph graphTranspose = this->graphTranspose();
    
    // all nodes are unvisited
    for (int i = 0; i < this->n; i++) {
        visited[i] = false;
    }
    
    // gauranted that each component has at least one node in it
    int max = 1;
    
    // find all SCC of each unvisited node in the stack
    while (!stack.empty()) {
        
        // keep track of # nodes in a component
        int number = 0;
        
        // take top vertex off stack
        int vertex = stack.top();
        stack.pop();
        
        // if the current node is unvisited then find the number of nodes in
        // its component
        if (!visited[vertex]) {
            graphTranspose.DFS_findCC(vertex, visited, number);
            
            // if this is the largest component then record that fact
            if (number > max) {
                max = number;
            }
        }
    }
    return max;
}
