/*
 file: main.cpp
 author: Owen Murphy
 assignment title: The UN Problem
 assignment description: Given
 due date: October 5, 2020
 date created: September 26, 2020
 date last modified: October 5, 2020
 */

#include "Person.hpp"
#include "Graph.hpp"

/*
 main()
 
 reads in all the person objects, creates a graph of integer nodes using the
 person objects' unique id and find the largest SCC of a direct graph. It then
 takes this number and substracts it from the total # of people at the UN
 
 parameters:
    argc: holds # of command line arguments
    argv: stores the command line arguments
 
 return:
    0 indicating succssful return
 */
int main(int argc, const char **argv) {
    
    bool onePerson = false; // base case condition
    
    vector<Person> p;   // stores the list of people at the UN conference
    
    readPplFromFile(p); // read input into container of people
    
    onePerson = p.size() == 1; // determine if one person that the conference
    
    /* If only one person then print that only one person at the conference */
    if (onePerson) {
        
        cout << 0 << endl;
        
    } else {
        
        /* # people > 1 so find the smallest subset S from the group of people... */
        Graph graph((int)p.size()); // instantiate a graph of # number of Persons
        
        graph.populateGraph(p);
        
        int k = graph.findSCC();
        
        cout << p.size() - k << endl;
    }
    
    return 0;
}
