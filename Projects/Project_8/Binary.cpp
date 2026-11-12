#include "Binary.hpp"

void writeToFile(ofstream& oFile, istream& input, ostream& out, int count) {
    int x;


    for (int i = 0; i < count; i++) {
        out << "\nNumber: ";
        input >> x;
        oFile.write((char*) &x, sizeof(int));

    }

}

void readFromFile(ifstream& iFile, ostream& output) {
    int x;

    iFile.read((char*) &x, sizeof(int));
    while (iFile) {
        output << x << endl;
        iFile.read((char*) &x, sizeof(int));
    }
}

void readFromFile(fstream& file, ostream& output) {
    int x;
    file.clear();
    file.seekg(0);
    file.read((char*) &x, sizeof(int));
    while (file) {
        output << x << endl;
        file.read((char*) &x, sizeof(int));
    }
}