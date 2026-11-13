/*
 file: main.cpp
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

/*
 main method called when the program executes
 
 parameters:
    int argc: number of command line arguments
    int argv: char array of char arrays of command line arguments
 
 return:
    0 for successful run
 */
int main(int argc, char **argv) {

    std::string magic = "AkJpeQliGB";
    
    std::map<short, int> mapCharToFreq;
    std::map<short, std::vector<bool> > charMappings;
    std::map<short, int>::iterator iter;
    std::priority_queue<HuffmanNode*, std::vector<HuffmanNode*>, Compare> minHeap;
    std::vector<int> encodings;
    std::string str = argv[1];
    
    if (str == "-huff") {
        std::cout << "huff command initiating" << std::endl;
        
        readMap(argv, mapCharToFreq);
        readAll(minHeap, mapCharToFreq);
        HuffmanNode* root = huff(minHeap);
        HuffmanNode* extraNode = minHeap.top();
        getEncodings(root, encodings, 0, charMappings);
        outputEncodings(argv, charMappings, magic, extraNode);
        
    } else if ("-unhuff") {
        std::cout << "unhuff command initiating" << std::endl;
        
        if (!checkMagicNumber(argv, magic)) {
            std::cerr << "File was not compressed by this program.\n";
            std::exit(1);
        }
        decodeFile(argv);
    }

    return 0;
}

