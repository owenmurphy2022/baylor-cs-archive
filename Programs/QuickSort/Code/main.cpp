/*
 file: main.cpp
 author: Owen Murphy
 assignment title: How to Pick a Pivot
 assignment description: Using first, final random, and median-of-three pivots,
 demonstrate each given 4 input files
 due date: September 21, 2020
 date created: September 19, 2020
 date last modified: September 21, 2020
 
 file:
    q-10k.txt
    q-10kR.txt
    q-10kSemi2.txt
    q-10kSemi4.txt
 */


#include "quickSort.hpp"


/*
 main()
 
 this main method is demonstrating the various partition method and displays
 the results as tables. Regards, Owen Murphy
 
 parameters:
    argc: holds # of command line arguments
    argv: holds the command line arguments
 
 return:
    0 indicating successful run
 */
int main(int argc, const char * argv[]) {

    const char sep = ' ';
    const int numW = 30;
    ifstream file;
    int size;
    int x;
    int capacity = 10000;
    int *a;
    int numComp;
    

    {
        cout << "Choosing the first element as the pivot\n\n";
        cout << setw(30) << left << "fileName"
             << setw(30) << left << "time (microseconds)"
             << setw(30) << left << "# comparisons";
        cout << endl;
        cout << setfill('-') << setw(80);
        cout << '-' << endl;
        
        {
            // Data Abstraction
            size = 0;
            a = new int[capacity];
            int numComp = 0;
             
            /* open file stream object */
            file.open("QuickSort10k.txt");
            
            /* check if file opened */
            if (!file) {
                cout << "File not open.\n";
                exit(EXIT_FAILURE);
            }
            
            /* read integers into file */
            while (file >> x) {
                a[size++] = x;
            }
            file.close(); // close file stream object
            auto start = high_resolution_clock::now();
            
            quickSort_first(a, 0, size - 1, &numComp);
            
            auto stop = high_resolution_clock::now();
            
            auto duration = duration_cast<microseconds>(stop - start);
        
            delete [] a;
            
            cout << left << setw(numW) << setfill(sep) << "QuickSort10k.txt";
            cout << left << setw(numW) << setfill(sep) << duration.count();
            cout << left << setw(numW) << setfill(sep) << numComp;
            cout << endl;
        }
        {
            // Data Abstraction
            size = 0;
            a = new int[capacity];
            int numComp = 0;
             
            /* open file stream object */
            file.open("QuickSort10kR.txt");
            
            /* check if file opened */
            if (!file) {
                cout << "File not open.\n";
                exit(EXIT_FAILURE);
            }
            
            /* read integers into file */
            while (file >> x) {
                a[size++] = x;
            }
            file.close(); // close file stream object
            auto start = high_resolution_clock::now();
            
            quickSort_first(a, 0, size - 1, &numComp);
            
            auto stop = high_resolution_clock::now();
            
            auto duration = duration_cast<microseconds>(stop - start);
        
            delete [] a;
            
            cout << left << setw(numW) << setfill(sep) << "QuickSort10kR.txt";
            cout << left << setw(numW) << setfill(sep) << duration.count();
            cout << left << setw(numW) << setfill(sep) << numComp;
            cout << endl;
            
        }
        {
            // Data Abstraction
            size = 0;
            a = new int[capacity];
            int numComp = 0;
             
            /* open file stream object */
            file.open("QuickSort10kSemi2.txt");
            
            /* check if file opened */
            if (!file) {
                cout << "File not open.\n";
                exit(EXIT_FAILURE);
            }
            
            /* read integers into file */
            while (file >> x) {
                a[size++] = x;
            }
            file.close(); // close file stream object
            auto start = high_resolution_clock::now();
            
            quickSort_first(a, 0, size - 1, &numComp);
            
            auto stop = high_resolution_clock::now();
            
            auto duration = duration_cast<microseconds>(stop - start);
        
            delete [] a;
            
            cout << left << setw(numW) << setfill(sep) << "QuickSort10kSemi2.txt";
            cout << left << setw(numW) << setfill(sep) << duration.count();
            cout << left << setw(numW) << setfill(sep) << numComp;
            cout << endl;
            
        }
        
        {
            // Data Abstraction
            size = 0;
            a = new int[capacity];
            int numComp = 0;
             
            /* open file stream object */
            file.open("QuickSort10kSemi4.txt");
            
            /* check if file opened */
            if (!file) {
                cout << "File not open.\n";
                exit(EXIT_FAILURE);
            }
            
            /* read integers into file */
            while (file >> x) {
                a[size++] = x;
            }
            file.close(); // close file stream object
            auto start = high_resolution_clock::now();
            
            quickSort_first(a, 0, size - 1, &numComp);
            
            auto stop = high_resolution_clock::now();
            
            auto duration = duration_cast<microseconds>(stop - start);
        
            delete [] a;
            
            cout << left << setw(numW) << setfill(sep) << "QuickSort10kSemi4.txt";
            cout << left << setw(numW) << setfill(sep) << duration.count();
            cout << left << setw(numW) << setfill(sep) << numComp;
            cout << endl;
        }
        
    }
    
    {
        cout << "\n\n\nChoosing the last element as the pivot\n\n";
        cout << setw(30) << left << "fileName"
             << setw(30) << left << "time (microseconds)"
             << setw(30) << left << "# comparisons";
        cout << endl;
        cout << setfill('-') << setw(80);
        cout << '-' << endl;
        
        {
            // Data Abstraction
            size = 0;
            a = new int[capacity];
            int numComp = 0;
             
            /* open file stream object */
            file.open("QuickSort10k.txt");
            
            /* check if file opened */
            if (!file) {
                cout << "File not open.\n";
                exit(EXIT_FAILURE);
            }
            
            /* read integers into file */
            while (file >> x) {
                a[size++] = x;
            }
            file.close(); // close file stream object
            auto start = high_resolution_clock::now();
            
            quickSort_final(a, 0, size - 1, &numComp);
            
            auto stop = high_resolution_clock::now();
            
            auto duration = duration_cast<microseconds>(stop - start);
        
            delete [] a;
            
            cout << left << setw(numW) << setfill(sep) << "QuickSort10k.txt";
            cout << left << setw(numW) << setfill(sep) << duration.count();
            cout << left << setw(numW) << setfill(sep) << numComp;
            cout << endl;
        }
        {
            // Data Abstraction
            size = 0;
            a = new int[capacity];
            int numComp = 0;
             
            /* open file stream object */
            file.open("QuickSort10kR.txt");
            
            /* check if file opened */
            if (!file) {
                cout << "File not open.\n";
                exit(EXIT_FAILURE);
            }
            
            /* read integers into file */
            while (file >> x) {
                a[size++] = x;
            }
            file.close(); // close file stream object
            auto start = high_resolution_clock::now();
            
            quickSort_final(a, 0, size - 1, &numComp);
            
            auto stop = high_resolution_clock::now();
            
            auto duration = duration_cast<microseconds>(stop - start);
        
            delete [] a;
            
            cout << left << setw(numW) << setfill(sep) << "QuickSort10kR.txt";
            cout << left << setw(numW) << setfill(sep) << duration.count();
            cout << left << setw(numW) << setfill(sep) << numComp;
            cout << endl;
            
        }
        {
            // Data Abstraction
            size = 0;
            a = new int[capacity];
            int numComp = 0;
             
            /* open file stream object */
            file.open("QuickSort10kSemi2.txt");
            
            /* check if file opened */
            if (!file) {
                cout << "File not open.\n";
                exit(EXIT_FAILURE);
            }
            
            /* read integers into file */
            while (file >> x) {
                a[size++] = x;
            }
            file.close(); // close file stream object
            auto start = high_resolution_clock::now();
            
            quickSort_final(a, 0, size - 1, &numComp);
            
            auto stop = high_resolution_clock::now();
            
            auto duration = duration_cast<microseconds>(stop - start);
        
            delete [] a;
            
            cout << left << setw(numW) << setfill(sep) << "QuickSort10kSemi2.txt";
            cout << left << setw(numW) << setfill(sep) << duration.count();
            cout << left << setw(numW) << setfill(sep) << numComp;
            cout << endl;
            
        }
        
        {
            // Data Abstraction
            size = 0;
            a = new int[capacity];
            int numComp = 0;
             
            /* open file stream object */
            file.open("QuickSort10kSemi4.txt");
            
            /* check if file opened */
            if (!file) {
                cout << "File not open.\n";
                exit(EXIT_FAILURE);
            }
            
            /* read integers into file */
            while (file >> x) {
                a[size++] = x;
            }
            file.close(); // close file stream object
            auto start = high_resolution_clock::now();
            
            quickSort_final(a, 0, size - 1, &numComp);
            
            auto stop = high_resolution_clock::now();
            
            auto duration = duration_cast<microseconds>(stop - start);
        
            delete [] a;
            
            cout << left << setw(numW) << setfill(sep) << "QuickSort10kSemi4.txt";
            cout << left << setw(numW) << setfill(sep) << duration.count();
            cout << left << setw(numW) << setfill(sep) << numComp;
            cout << endl;
        }
        
    }
    
    {
        cout << "\n\n\nChoosing random element as the pivot\n\n";
        cout << setw(30) << left << "fileName"
             << setw(30) << left << "time (microseconds)"
             << setw(30) << left << "# comparisons";
        cout << endl;
        cout << setfill('-') << setw(80);
        cout << '-' << endl;
        
        {
            // Data Abstraction
            size = 0;
            a = new int[capacity];
            int numComp = 0;
             
            /* open file stream object */
            file.open("QuickSort10k.txt");
            
            /* check if file opened */
            if (!file) {
                cout << "File not open.\n";
                exit(EXIT_FAILURE);
            }
            
            /* read integers into file */
            while (file >> x) {
                a[size++] = x;
            }
            file.close(); // close file stream object
            auto start = high_resolution_clock::now();
            
            quickSort_random(a, 0, size - 1, &numComp);
            
            auto stop = high_resolution_clock::now();
            
            auto duration = duration_cast<microseconds>(stop - start);
        
            delete [] a;
            
            cout << left << setw(numW) << setfill(sep) << "QuickSort10k.txt";
            cout << left << setw(numW) << setfill(sep) << duration.count();
            cout << left << setw(numW) << setfill(sep) << numComp;
            cout << endl;
        }
        
        {
            // Data Abstraction
            size = 0;
            a = new int[capacity];
            int numComp = 0;
             
            /* open file stream object */
            file.open("QuickSort10kR.txt");
            
            /* check if file opened */
            if (!file) {
                cout << "File not open.\n";
                exit(EXIT_FAILURE);
            }
            
            /* read integers into file */
            while (file >> x) {
                a[size++] = x;
            }
            file.close(); // close file stream object
            auto start = high_resolution_clock::now();
            
            quickSort_random(a, 0, size - 1, &numComp);
            
            auto stop = high_resolution_clock::now();
            
            auto duration = duration_cast<microseconds>(stop - start);
        
            delete [] a;
            
            cout << left << setw(numW) << setfill(sep) << "QuickSort10kR.txt";
            cout << left << setw(numW) << setfill(sep) << duration.count();
            cout << left << setw(numW) << setfill(sep) << numComp;
            cout << endl;
            
        }
        
        {
            // Data Abstraction
            size = 0;
            a = new int[capacity];
            int numComp = 0;
             
            /* open file stream object */
            file.open("QuickSort10kSemi2.txt");
            
            /* check if file opened */
            if (!file) {
                cout << "File not open.\n";
                exit(EXIT_FAILURE);
            }
            
            /* read integers into file */
            while (file >> x) {
                a[size++] = x;
            }
            file.close(); // close file stream object
            auto start = high_resolution_clock::now();
            
            quickSort_random(a, 0, size - 1, &numComp);
            
            auto stop = high_resolution_clock::now();
            
            auto duration = duration_cast<microseconds>(stop - start);
        
            delete [] a;
            
            cout << left << setw(numW) << setfill(sep) << "QuickSort10kSemi2.txt";
            cout << left << setw(numW) << setfill(sep) << duration.count();
            cout << left << setw(numW) << setfill(sep) << numComp;
            cout << endl;
            
        }
        
        {
            // Data Abstraction
            size = 0;
            a = new int[capacity];
            int numComp = 0;
             
            /* open file stream object */
            file.open("QuickSort10kSemi4.txt");
            
            /* check if file opened */
            if (!file) {
                cout << "File not open.\n";
                exit(EXIT_FAILURE);
            }
            
            /* read integers into file */
            while (file >> x) {
                a[size++] = x;
            }
            file.close(); // close file stream object
            auto start = high_resolution_clock::now();
            
            quickSort_random(a, 0, size - 1, &numComp);
            
            auto stop = high_resolution_clock::now();
            
            auto duration = duration_cast<microseconds>(stop - start);
        
            delete [] a;
            
            cout << left << setw(numW) << setfill(sep) << "QuickSort10kSemi4.txt";
            cout << left << setw(numW) << setfill(sep) << duration.count();
            cout << left << setw(numW) << setfill(sep) << numComp;
            cout << endl;
        }
    }
    
    {
        cout << "\n\n\nChoosing median-of-three element as the pivot\n\n";
        cout << setw(30) << left << "fileName"
             << setw(30) << left << "time (microseconds)"
             << setw(30) << left << "# comparisons";
        cout << endl;
        cout << setfill('-') << setw(80);
        cout << '-' << endl;
        
        {
            // Data Abstraction
            size = 0;
            a = new int[capacity];
            int numComp = 0;
             
            /* open file stream object */
            file.open("QuickSort10k.txt");
            
            /* check if file opened */
            if (!file) {
                cout << "File not open.\n";
                exit(EXIT_FAILURE);
            }
            
            /* read integers into file */
            while (file >> x) {
                a[size++] = x;
            }
            file.close(); // close file stream object
            auto start = high_resolution_clock::now();
            
            quickSort_median(a, 0, size - 1, &numComp);
            
            auto stop = high_resolution_clock::now();
            
            auto duration = duration_cast<microseconds>(stop - start);
        
            delete [] a;
            
            cout << left << setw(numW) << setfill(sep) << "QuickSort10k.txt";
            cout << left << setw(numW) << setfill(sep) << duration.count();
            cout << left << setw(numW) << setfill(sep) << numComp;
            cout << endl;
        }
        
        {
            // Data Abstraction
            size = 0;
            a = new int[capacity];
            int numComp = 0;
             
            /* open file stream object */
            file.open("QuickSort10kR.txt");
            
            /* check if file opened */
            if (!file) {
                cout << "File not open.\n";
                exit(EXIT_FAILURE);
            }
            
            /* read integers into file */
            while (file >> x) {
                a[size++] = x;
            }
            file.close(); // close file stream object
            auto start = high_resolution_clock::now();
            
            quickSort_median(a, 0, size - 1, &numComp);
            
            auto stop = high_resolution_clock::now();
            
            auto duration = duration_cast<microseconds>(stop - start);
        
            delete [] a;
            
            cout << left << setw(numW) << setfill(sep) << "QuickSort10kR.txt";
            cout << left << setw(numW) << setfill(sep) << duration.count();
            cout << left << setw(numW) << setfill(sep) << numComp;
            cout << endl;
            
        }
        
        {
            // Data Abstraction
            size = 0;
            a = new int[capacity];
            int numComp = 0;
             
            /* open file stream object */
            file.open("QuickSort10kSemi2.txt");
            
            /* check if file opened */
            if (!file) {
                cout << "File not open.\n";
                exit(EXIT_FAILURE);
            }
            
            /* read integers into file */
            while (file >> x) {
                a[size++] = x;
            }
            file.close(); // close file stream object
            auto start = high_resolution_clock::now();
            
            quickSort_median(a, 0, size - 1, &numComp);
            
            auto stop = high_resolution_clock::now();
            
            auto duration = duration_cast<microseconds>(stop - start);
        
            delete [] a;
            
            cout << left << setw(numW) << setfill(sep) << "QuickSort10kSemi2.txt";
            cout << left << setw(numW) << setfill(sep) << duration.count();
            cout << left << setw(numW) << setfill(sep) << numComp;
            cout << endl;
            
        }
        
        {
            // Data Abstraction
            size = 0;
            a = new int[capacity];
            int numComp = 0;
             
            /* open file stream object */
            file.open("QuickSort10kSemi4.txt");
            
            /* check if file opened */
            if (!file) {
                cout << "File not open.\n";
                exit(EXIT_FAILURE);
            }
            
            /* read integers into file */
            while (file >> x) {
                a[size++] = x;
            }
            file.close(); // close file stream object
            auto start = high_resolution_clock::now();
            
            quickSort_median(a, 0, size - 1, &numComp);
            
            auto stop = high_resolution_clock::now();
            
            auto duration = duration_cast<microseconds>(stop - start);
        
            delete [] a;
            
            cout << left << setw(numW) << setfill(sep) << "QuickSort10kSemi4.txt";
            cout << left << setw(numW) << setfill(sep) << duration.count();
            cout << left << setw(numW) << setfill(sep) << numComp;
            cout << endl;
        }
    }
    
    
    return 0;
}

