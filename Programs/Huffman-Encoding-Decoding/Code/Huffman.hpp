/*
 file: Huffman.hpp
 author: Owen Murphy
 assignment title: Huffman Encoding
 assignment description: progrom should be able to huff and unhuff a file
     -huff take input file and prodcues a compressed file with a magic number
     -unhuff takes compressed output file, determines if magic number is valid,
         if so, it decompresses the file, producing the exact same input file
 due date: November 23, 2020
 date created: November 12, 2020
 date dlast modified: November 23, 2020
 */

#ifndef Huffman_hpp
#define Huffman_hpp

#include <iostream>         // cout, cin, cerr, operator>>(), operator<<()
#include <fstream>          // fstream, ofstream, ifstream, operator>>(), operator<<(), get()
#include <map>              // map<type 1, type 2>, map[...] = ,
#include <vector>           // vector<>, push_back(), at(), size()
#include <queue>            // priority_queue<>, .push
#include <string>           // getline(), compare(),
#include <sstream>          // operator<<(), operator>>(), str()
#include <cstdlib>          // exit()

using namespace std;

class HuffmanNode {
private:
    
    short               key;        // stores ASCI representation of a char
    unsigned long long  freq;       // stores freq of char
    
    HuffmanNode *left;              // stores pointer to left child
    HuffmanNode *right;             // stores pointer to right child
    
public:
    
    /*
     constructor initializes a huffman node given a ASCII rep char and its
     frequency, constructor is used to construct a new
     HuffmanNode during reading the input file to construct the priority queue
     with the leaf nodes in it first
     
     parameters:
        short k: stores ASCII representation of char
        unsigned int f: stores frequency of char, unsigned because it is non-negative
     
     return:
        none
     */
    HuffmanNode(short k, unsigned long long f);
    
    /*
     constructor initializes a huffman node given a ASCII rep char and its
     frequency, used to construct new node with left, right child's during
     reconstruct method
     
     parameters:
        short: key to be assigned to
        HuffmanNode *: left child to be assingned to
        HuffmanNode *: right child to be assigned to
     */
    HuffmanNode(short, HuffmanNode *, HuffmanNode *);
    
    /*
     returns the key
     */
    short getKey ();
    
    /*
     returns the frequency
     */
    unsigned long long getFreq();
    
    /*
     sets the left child to node passed in
     */
    void setLeft(HuffmanNode*);
    
    /*
     returns the left child
     */
    HuffmanNode *getLeft();
    
    /*
     sets the right child
     */
    void setRight(HuffmanNode*);
    
    /*
     returns the right child
     */
    HuffmanNode *getRight();
};

/*
 struct Compare is used to define our own comparison with the priority_queue
 c++ stl library
 
 parameters:
    node1 and node2 are the two nodes with frequencies to compare
 
 return:
    nodes in ascending order by their frequency
 */
struct Compare {
    bool operator() (HuffmanNode *node1, HuffmanNode *node2) {
        return node1->getFreq() > node2->getFreq();
    }
};

/*
 reads from the command line arguments passed in and opens file, creating the
 frequency table using a map, with ASCII rep of character as key and
 their fequency as the value
 
 parameters:
    char **: command line arguments
    myMap: map to hold the frequency table
 
 return:
    nothing
 */
void readMap(char **, map<short, int> &myMap);

/*
 takes the map of frequencies and makes HuffmanNodes out of all the key/value
 pairs in the fequency table
 
 parameters:
    heap: stdl priority queue structure taken from stl library
    myMap: frequency table
 
 */
void readAll(priority_queue<HuffmanNode*, vector<HuffmanNode*>, Compare> &heap, map<short, int> &myMap);

/*
 takes heap and does the huffman operation:
    - take 2 nodes from heap, popping each one
    - make new node, with node.freq = node1.freq + node2.freq
    - make node1 the left child, node2 the right child
    - place the new node on heap
    - repeat until one node left
 
 parameters:
    heap: holds priority queue of the HuffmanNodes
 
 returns:
    pointer to the root node of the tree
 */
HuffmanNode* huff(priority_queue<HuffmanNode*, vector<HuffmanNode*>, Compare>& heap);

/*
 given the Huffman tree constructed from @huff() operation, create a map with
 the key being the ASCII rep of the char and the value being the encoding
 found from the huffman tree
 
 parameters:
    HuffmanNode *: pointer to the root of the Huffman tree
    vector<int> &: encodings for each ASCII rep of char
    int: keeps track of the current bit in the array
    map<short, vector<bool> > &: huffman encoding table
 
 return:
    nothing
 */
void getEncodings(HuffmanNode *, vector<int> &, int, map<short, vector<bool> > &);

/*
 reads input file from the command line arugments, outputs the magic number as first line,
 then outputs the tree in the file, then for each char outputs
 the Huffman encoding for the char. Simulating a compression algorithm
 
 parameters:
     char **: command line arguments
     map<short, vector<bool> > &: huffman encoding table
     string magicNumber: first line to check if file was encoded by this program
     HuffmanNode *: pointer to root node of the Huffman tree
 
 return:
    nothing
 */
void outputEncodings(char **, map<short, vector<bool> > &, string magicNumber, HuffmanNode *);

/*
 takes an output file, and does the following output:
    - if IS a leaf node, output a 1 bit and the key of a the leaf node
    - else output a 0 and output the left-subtree and then the right-subtree
 
 parameters:
     ofstream &: file to be output to
     HuffmanNode *: pointer to root of Huffman tree
 */
void outputTree(ofstream &, HuffmanNode *);




// These functions are for "-unhuff"

/*
 checks if the file to be decompressed was compressed by this same program
 by checking if string value at top of file is same as one in the program
 
 parameter:
    char **: command line arguments
    string: magic number to be checked with
 
 return:
    true if file was compressed by same program, o.w. false
 */
bool checkMagicNumber(char **, string);

/*
 takes intput file and reconstructs the tree in the opposite manner that the
 @outputTree() method outputted the tree
 
 parameters:
    ifstream &: input file to be read from
 
 return:
    HuffmanNode *: pointer to root node of the tree
 */
HuffmanNode* reconstructTree(ifstream &);

/*
 takes the command line arguments and decompresses the compressed file
 and outputs the uncompressed file
 
 parameters:
    char **: command line arguments
 
 return:
    nothing
 */
void decodeFile(char **);

#endif /* Huffman_hpp */
