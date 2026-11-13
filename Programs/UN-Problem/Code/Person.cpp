/*
 file: Person.cpp
 author: Owen Murphy
 assignment title: The UN Problem
 assignment description: Given
 due date: October 5, 2020
 date created: September 26, 2020
 date last modified: October 5, 2020
 */

#include "Person.hpp"

Person::Person(int id, string n, string n1, vector<string> n2) {
    this->id = id;
    this->name = n;
    this->langSpeaks = n1;
    
    for (string s : n2) {
        this->langUnderstands.push_back(s);
    }
}

int Person::getID() {
    return this->id;
}

string Person::getName() {
    return this->name;
}
string Person::getlangSpeaks() {
    return this->langSpeaks;
}
vector<string> Person::getlangUnderstand() {
    return this->langUnderstands;
}

void Person::toString() {
    cout << "Person[id=" << this->id << ", name=" << this->name
         << ", speaks=" + this->langSpeaks + ", understands={";
    
    
    for (string s : this->getlangUnderstand()) {
        cout << s << ", ";
    }
    cout << "}]\n";
}

void readPplFromFile(vector<Person> &listPeople) {
    string line, name, speaks, understandTemp;
    vector<string> understand;

    int id = 0; // unique identifier
    
    // read in all lines of input
    while (getline(cin, line)) {
        stringstream sStream;
        
        // clear stream and output line onto buffer
        sStream.str("");
        sStream.clear();
        sStream << line;
        
        // read in name and speaks
        sStream >> name >> speaks;
        
        // person can also understand the language they speak
        understand.push_back(speaks);
        
        // read in all languages understood, if anymore
        while (sStream >> understandTemp) {
            understand.push_back(understandTemp);
        }
        
        // create a new person object
        listPeople.push_back(Person(id, name, speaks, understand));
        
        understand.clear();
        id++;
        
    }
}
