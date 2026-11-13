#include <iostream>
#include <ctime>
#include <cstdlib>

using namespace std;

const int CAP = 10000;


void quickSort(int *a, int low, int high);

int partition(int *a, int low, int high);

void bucketSort(int *a, int *b, int size, int max);

int main() {

    clock_t start;
    double duration;

    srand((unsigned)time(NULL));

    int *n = new int[CAP];
    int *n2 = new int[CAP];



    /* Test 1 */
    for (int j = 0; j < 100; j++) {

        /* 1 */
        for (int i = 0; i < CAP; i++) {
            n[i] = rand() % 50;
            n2[i] = rand() % 50;
        }
        start = clock();
        quickSort(n, 0, CAP - 1);
        duration = (clock() - start) / (double) CLOCKS_PER_SEC;

        cout << "\n\nquick  -> time: " << (clock() - start);
        cout << " clicks (" << duration << " sec)" << endl;

        int max = n2[0];
        for (int i = 1; i < CAP; i++) {
            if (n2[i] > max) {
                max = n2[i];
            }
        }
        int *b = new int[max];

        start = clock();
        bucketSort(n2, b,CAP - 1, max);
        for (int i = 0; i < max; i++) {
            // print bucket
        }
        duration = (clock() - start) / (double) CLOCKS_PER_SEC;

        cout << "bucket -> time: " << (clock() - start);
        cout << " clicks (" << duration << " sec) -> max: " << max << endl;

    }

    /* Test 2 */
    int l = 50; // size of array
    delete [] n;
    n = new int[l];
    n2 = new int[l];

    for (int j = 0; j < 100; j++) {
        for (int i = 0; i < l; i++) {
            n[i] = (rand() % 100000) + 10000;
            n2[i] = (rand() % 100000) + 10000;
        }

        start = clock();
        quickSort(n, 0, l - 1);
        duration = (clock() - start) / (double) CLOCKS_PER_SEC;
        cout << "\n\nquick  -> time: " << (clock() - start);
        cout << " clicks (" << duration << " sec)" << endl;

        int max = n2[0];
        for (int i = 1; i < CAP; i++) {
            if (n2[i] > max) {
                max = n2[i];
            }
        }
        int *b = new int[max];

        start = clock();
        bucketSort(n2, b,CAP - 1, max);
        for (int i = 0; i < max; i++) {
            // print
        }
        duration = (clock() - start) / (double) CLOCKS_PER_SEC;

        cout << "bucket -> time: " << (clock() - start);
        cout << " clicks (" << duration << " sec) -> max: " << max << endl;
    }

    /* Finding values m and n for equal */

    int nVal = 1000;
    int max;

    cout << "\n\nFinding m & n values\n";

    {
        for (int i = 0; i < l; i++) {
            n[i] = (rand() % 100);
            n2[i] = (rand() % 100);
        }

        start = clock();
        quickSort(n, 0, l - 1);
        duration = (clock() - start) / (double) CLOCKS_PER_SEC;
        cout << "\nquick  -> time: " << (clock() - start);
        cout << " clicks (" << duration << " sec)" << endl;

        max = n2[0];
        for (int i = 1; i < CAP; i++) {
            if (n2[i] > max) {
                max = n2[i];
            }
        }
        int *b = new int[max];

        start = clock();
        bucketSort(n2, b, CAP - 1, max);
        for (int i = 0; i < max; i++) {
            // print bucket
        }
        duration = (clock() - start) / (double) CLOCKS_PER_SEC;

        cout << "bucket -> time: " << (clock() - start);
        cout << " clicks (" << duration << " sec) -> max: " << max << endl;
    }

    cout << "n: " << nVal << "\nm: " << max << endl;

    /*
     * BucketSort vs. Quicksort:
     *
     *  BucketSort performs best when m is small while quicksort performs best
     *  when n is small. This is logical for the reasons below:
     *
     *  For bucketsort we have an
     *  array of size 0 to m - 1, m being the largest integer in the array to
     *  be sorted. If m is large, then we have a very large array to traverse
     *  when printing. When m is small we do not have traverse such a big array
     *
     *  For quicksort we know that if n is large then we have a very large log n
     *  recursive calls and it does not matter how big the largest integer is.
     *  Conversly, when n is small we don't have as many recursive calls to
     *  perform.
     *
     *
     *  One set of values for m and n where each perform approximately equal are
     *  m = 98 and n = 1000.
     * */
    return 0;
}


void quickSort(int *a, int low, int high) {
    if (low < high) {
        int pIndex = partition(a, low, high);
        quickSort(a, low, pIndex - 1);
        quickSort(a, pIndex + 1, high);
    }
}

int partition(int *a, int low, int high) {
    int pivotVal = a[low];
    int pivotPos = low;

    for (int pos = low + 1; pos <= high; pos++) {
        if (a[pos] < pivotVal) {
            swap(a[pivotPos+1], a[pos]);
            swap(a[pivotPos+1], a[pivotPos]);
            pivotPos++;
        }
    }
    return pivotPos;
}

void bucketSort(int *a, int *b, int size, int max) {
    for (int i = 0; i < max; i++) {
        b[i] = 0;
    }
    for (int i = 0; i < size; i++) {
        b[a[i]] += 1;
    }
}