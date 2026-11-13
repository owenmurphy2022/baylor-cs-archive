/*
 file: Person.hpp
 author: Owen Murphy
 assignment title: The UN Problem
 assignment description: Given
 due date: October 5, 2020
 date created: September 26, 2020
 date last modified: October 5, 2020
 */

#ifndef Person_hpp
#define Person_hpp

#include <iostream> // cout, cin, cerr
#include <vector>   // vector<typeName>
#include <fstream>  // fstream
#include <string>   // string, getline()
#include <sstream>  // stringstream
#include <list>     // list
#include <stack>    // stack, 


using namespace std;

class Person {
private:
    int id;
    string name;
    string langSpeaks;
    vector<string> langUnderstands;
    
public:
    
    /*
     Person()
     
     Default constructor takes an int representing id, string represeting name,
     2nd string representing the language the person speaks, and a vector of strings
     the person can understand which is always ≥ 1 language. It then assign the passed
     in paramters to the members of the instance
     
     parameters:
        int: represents the id
        string: represents the name of person
        string: represents the language person speaks
        vector<string> represents the list of lanugages the person understands
     
     return:
        nothing
     */
    Person(int, string, string, vector<string>);
    
    /*
     getId()
     
     getter method that returns the person's id
     
     paramters:
        none
     
     return:
        integer representing the id associated with the person
     */
    int     getID(void);
    
    /*
     getName()
     
     getter method that retrieves the name of the person instance
     
     parameters:
        none
     
     return:
        string representing the person's name
     */
    string  getName(void);
    
    /*
     getlangSpeaks
    
     getter method that retrieves the language the person speaks
     
     parameters:
        none
     
     return:
        string rerpresenting the language the person speaks
     */
    string  getlangSpeaks(void);
    
    /*
     getlangUnderstand()
     
     getter method retrieves the languages ≥ 1 the person speaks
     
     parameters:
        none
     
     return:
        vector<string> represeting the list of languages the person understands
     */
    vector<string> getlangUnderstand(void);
    
    /*
     toString()
     
     method for printing all the data members associated with an instance of a person
     Primarily used for debugging
     
     parameters:
        none
     
     return:
        none
     */
    void toString(void);
    
};

/*
 readPplFromFile()
 
 methd for reading from a file the person
 
 paramters:
    vector<Person>: holds reference to Person objects and modifies it
 
 return:
    nothing
 */
void readPplFromFile(vector<Person> &);


#endif /* Person_hpp */
