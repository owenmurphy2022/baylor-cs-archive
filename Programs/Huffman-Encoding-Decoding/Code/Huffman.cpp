/*
 file: Huffman.cpp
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

#include "Huffman.hpp"

HuffmanNode::HuffmanNode(short k, unsigned long long f) {
    this->key   = k;
    this->freq  = f;
    this->left  = this->right = nullptr;
}

HuffmanNode::HuffmanNode(short k, HuffmanNode *l, HuffmanNode *r) {
    this->key   = k;
    this->left  = l;
    this->right = r;
}

short HuffmanNode::getKey () {
    return this->key;
}

unsigned long long HuffmanNode::getFreq() {
    return this->freq;
}

void HuffmanNode::setLeft(HuffmanNode* node) {
    this->left = node;
}



HuffmanNode *HuffmanNode::getLeft() {
    return this->left;
}

void HuffmanNode::setRight(HuffmanNode* node) {
    this->right = node;
}

HuffmanNode *HuffmanNode::getRight() {
    return this->right;
}


void readMap(char **argv, map<short, int> &myMap) {
    
    // open the file to be read in from
    fstream file(argv[2]);
    map<short, int>::iterator iter; // declare iterator to iterate thru map
    
    // check if file opened
    if (!file) {
        cerr << "Error, input file "
             << argv[2] << " not open." << endl;
        exit(1);
    }
    
    // variable declarations
    char c;
    bool done = false;  // loop control variable for when we read '-' end of file char
    
    // read all the characters in the file
    while (file.get(c) && !done) {
        
        // if we reach '-' then we are done reading file
        if (c == '-') {
            done = true;
            
        } else {
            
            // convert the char to its ASCII representation and store in short data type
            // i.e. a byte
            short i = (short) c;
            
            iter = myMap.find(i); // search for the char (short) in map
            
            // case that the ASCII rep of char is not in map yet
            if (iter == myMap.end()) {
                myMap[i] = 1;
            }
            
            // case that the char is already in map, then update the freq table
            else {
                myMap[i] += 1;
            }
        }
    }
    
    // close resource
    file.close();
}


void readAll(priority_queue<HuffmanNode*, vector<HuffmanNode*>, Compare> &heap, map<short, int> &myMap) {
    
    map<short, int>::iterator iter; // declare iterator to iterate thru map
    
    // read freq table, key = ASCII rep and value = freq
    for (iter = myMap.begin(); iter != myMap.end(); iter++) {
        heap.push(new HuffmanNode(iter->first, iter->second));
    }
}

HuffmanNode* huff(priority_queue<HuffmanNode*, vector<HuffmanNode*>, Compare>& heap) {
    
    // iterate over the priority queue while it has more than 2 nodes
    while (heap.size() > 1) {
        
        // declare left and right nodes
        HuffmanNode *node, *left, *right;
        
        // get 1st lowest freq node
        left = heap.top();
        heap.pop();
        
        // get 2nd lowest freq node
        right = heap.top();
        heap.pop();
        
        // create a new node with the 1st lowest and 2nd lowest as children
        node = new HuffmanNode(-1, left->getFreq() + right->getFreq());
        node->setLeft(left);
        node->setRight(right);
        
        // push the new node back on the heap
        heap.push(node);
    }
    
    // return the top of the heap
    return heap.top();
}


void getEncodings(HuffmanNode* node, vector<int> &encoding, int index, map<short, vector<bool> > &charMappings) {

    // while left, it is 0 bit for the encoding
    if (node->getLeft()) {
        //cout << encoding.size() << " " << index << endl;
        if (index >= encoding.size()) {
            encoding.push_back(0);
        } else {
            encoding.at(index) = 0;
        }
        
        // recurse on the left side of the tree
        getEncodings(node->getLeft(), encoding, index + 1, charMappings);
    }
  
    // while going right, it is 1 bit for the encoding
    if (node->getRight()) {
        if (index >= encoding.size()) {
            encoding.push_back(1);
        } else {
            encoding.at(index) = 1;
        }
        // recurse of the right side of the tree
        getEncodings(node->getRight(), encoding, index + 1, charMappings);
    }

    // only when we arrive at a left node, that is, a key in the Alphabet, then
    // do we know we are finished and can print the encoding for the key
    if (!node->getLeft() && !node->getRight()) {
        for (int i = 0; i < index; i++) {
            charMappings[node->getKey()].push_back(encoding[i]);
        }
    }
}

void outputEncodings(char **argv, map<short, vector<bool> > &charMappings, string magicNumber, HuffmanNode *node) {
    
    // initialize open files
    ofstream outputFile(argv[3]);
    ifstream intputFile(argv[2]);
    
    // check if inputFile and outputFile are open
    if (!outputFile) {
        cerr << "Error, output file "
             << argv[3] << " not open.\n";
        exit(1);
    } else if (!intputFile) {
        cerr << "Error, input file "
             << argv[2] << " not open.\n";
        exit(1);
    }
    
    // output the magic number as the first line in the file
    outputFile << magicNumber << endl;
    
    // output the tree
    outputTree(outputFile, node);
    
    // declare and/or intitialize variables for loop
    char x;
    bool done = false;
    map<short, vector<bool> >::iterator iter;
    
    // process every character in input file
    while ((intputFile >> x) && !done) {
        
        // '-' indicates end of file
        if (x == '-') {
            done = true;
            
        } else {
            
            // output the encoding for each character
            short charVal= (short) x;
            for (int i = 0; i < charMappings[charVal].size(); i++) {
                outputFile << charMappings[charVal].at(i);
            }
        }
    }
    
    // close the resource, i.e. file handle
    outputFile.close();
    intputFile.close();
}

void outputTree(ofstream &file, HuffmanNode *node) {
    // case that is it is a leaf node
    if (node->getKey() != -1) {
        file << 1;
        file << (char)node->getKey();
    }
    
    // case that it is not a leaf node
    else {
        file << 0;
        outputTree(file, node->getLeft());
        outputTree(file, node->getRight());
    }
}


// beginning of decoding functions

bool checkMagicNumber(char **argv, string str) {
    
    // initialize file open
    ifstream file(argv[2]);
    string strCompare;
    
    // check if file opened
    if (!file) {
        cerr << "Error could not open " << argv[2] << "." << endl;
        exit(1);
    }
    
    // read the first that "should" contain the magic number
    getline(file, strCompare);
    
    // determine if it is the same magic number 
    if (str.compare(strCompare) == 0) {
        return true;
    } else {
        return false;
    }
}

HuffmanNode* reconstructTree(ifstream &file) {
    char c; // declare variable
    
    file.get(c); // read in the character to be evaluated
    
    // case that we have come up on a leaf
    if (c == '1') {
        file.get(c); // get the n-bit value/character
        
        // make a new node with no children
        return new HuffmanNode((short)c, nullptr, nullptr);
    }
    
    // case that we have a node that is NOT a leaf,
    // we reconsruct the left-subtree first, then the right,
    // in the order that we put the tree when encoded in file
    else {
        HuffmanNode * left = reconstructTree(file);
        HuffmanNode *right = reconstructTree(file);
        
        // make a new node with left and right children, -1 indicates NOT leaf node
        return new HuffmanNode(-1, left, right);
    }
}

void decodeFile(char **argv) {
    
    // initialize files to be read and wrote to
    ifstream inputFile(argv[2]);
    ofstream outputFile(argv[3]);
    string str;                     // used to throw magic number
    
    // check if files opened
    if (!inputFile) {
        cerr << "Error, input file "
             << argv[2] << " not open.\n";
        exit(1);
    } else if (!outputFile) {
        cerr << "Error, output file "
             << argv[3] << " not open.\n";
        exit(1);
    }
    
    // already confirmed magic number, throwing away now...
    getline(inputFile, str);
    
    
    HuffmanNode *root = reconstructTree(inputFile); // node will keep track of
                                                    // the top of the top, to use again
    HuffmanNode *node = root;                       // start the node at top of tree
    
    char c;     // variable delcaration
    
    // read every bit in the file
    while (inputFile.get(c)) {
        
        // if 0 bit then go left
        if (c == '0') {
            node = node->getLeft();
        }
        
        // else 1 bit, go right
        else {
            node = node->getRight();
        }
        
        // case that we have a leaf, covnert the leaf's key to a char and output
        // to output file
        if (node->getLeft() == nullptr && node->getRight() == nullptr) {
            outputFile << (char)node->getKey();
            node = root;
        }
    }
    
    // output the end of file character again
    outputFile << '-';
    
    // close resources
    inputFile.close();
    outputFile.close();
}
