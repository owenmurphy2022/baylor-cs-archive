

#include <iostream>

using namespace std;

char **strStrTok( char *, char );

int main () {
    cout << "Program started\n\n";
    
    char a = ',';
    char b[] = "Hello,Owen,Murphy?,\nOwen says:,I am good,Thanks";

    
    char **dest = strStrTok(b, a);
    int i = 0;
    while (dest[i] != NULL) {
        cout << dest[i] << " ";
        i++;
    }
    
    
    
    cout << "\n\nEnd program\n";
    return 0;
}

char **strStrTok(char *str, char a) {
    
    int size = 0, capacity = 2;
    char **arrayCstrings = new char *[capacity];
    int i = 0;
    arrayCstrings[i] = str;
    while (*str != '\0') {
        if (*str == ',') {
            i++;
            *str = '\0';
            str++;
            if (size >= capacity) {
                capacity *= 2;
                char **temp = new char *[capacity];
                for (int i = 0; i < size; i++) {
                    temp[i] = arrayCstrings[i];
                }
                delete [] arrayCstrings;
                arrayCstrings = temp;
                temp = nullptr;
            }
            arrayCstrings[i] = str;
            
        } else {
            str++;
        }
    }
    i++;
    arrayCstrings[i] = NULL;
    
    return arrayCstrings;
}
/*
int intNum = num, totalCount = 0;
double rightSide = num - intNum;
int rightSideInt;

rightSideInt = convertDecmialToInt(rightSide, totalCount);*/
/*
 * void convertRightFloat(double *, int *, int *);
 
int leftNum = intNum;
while (static_cast<double>(intNum) / 10 > 0) {
    intNum /= 10;
    totalCount++;
}

char dblArray[totalCount + 1];

int count = 0;
while (static_cast<double>(intNum) / 10 > 0) {
    int i = intNum % 10;
    *cstr++ = i + '0';
    intNum /= 10;
    count++;
}
char *endOfCstr = cstr;
for (int i = 0; i < count / 2; i++) {
    char a = *cstr;
    *cstr = *endOfCstr;
    *endOfCstr = a;
    cstr++;
    endOfCstr--;
}
int convertDecmialToInt(double &rightSide, int &totalCount) {
    int returnVal = 0, done = 0, temp;
    totalCount = 0;
    int count = 0;
    while (totalCount < 2) {
        if (rightSide <= 1.0) {
            rightSide *= 10;
            temp = rightSide;
            returnVal *= 10;
            returnVal += temp;
            rightSide -= temp;
            totalCount++;
        }
        if (rightSide < .0001) {
            done = 1;
        }
    }
    return returnVal;
}
*/
