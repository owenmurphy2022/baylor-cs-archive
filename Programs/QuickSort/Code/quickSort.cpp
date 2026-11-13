/*
 file: quickSort.cpp
 author: Owen Murphy
 assignment title: How to Pick a Pivot
 assignment description: Using first, final random, and median-of-three pivots,
 demonstrate each given 4 input files
 due date: September 21, 2020
 date created: September 19, 2020
 date last modified: September 21, 2020
 
 */
#include "quickSort.hpp"

void quickSort_first(int *a, int low, int high, int *k) {
    if (low < high) {
        int p = partiition_first(a, low, high, k);
        
        quickSort_first(a, low, p - 1, k);
        quickSort_first(a, p + 1, high, k);
    }
}

int partiition_first(int *a, int low, int high, int *k) {
    int pivot = a[low];
    
    int left = low, right = high;
    bool currPointer = 1; // 0 -> left ; 1 -> right
    
    while (left != right) {
        
        if (currPointer == 1) {
            
            if (a[right] < pivot) {
                a[left++] = a[right];
                currPointer = 0;
            } else {
                right--;
            }
        } else if (currPointer == 0) {
        
            
            if (a[left] > pivot) {
                a[right--] = a[left];
                currPointer = 1;
            } else {
                left++;
            }
        }
    }
    
    a[left] = pivot;
    
    *k = *k + high - low;
    
    return left;
}


void quickSort_final(int *a, int low, int high, int *k) {
    if (low < high) {
        int p = partiition_final(a, low, high, k);
        
        quickSort_final(a, low, p - 1, k);
        quickSort_final(a, p + 1, high, k);
    }
}

int partiition_final(int *a, int low, int high, int *k) {
    
    int pivot = a[high];
    swap(a[high], a[low]);
    
    int left = low, right = high;
    bool currPointer = 1; // 0 -> left ; 1 -> right
    
    
    while (left != right) {
        
        if (currPointer == 1) {
            
            if (a[right] < pivot) {
                a[left++] = a[right];
                currPointer = 0;
            } else {
                right--;
            }
        } else if (currPointer == 0) {
        
            
            if (a[left] > pivot) {
                a[right--] = a[left];
                currPointer = 1;
            } else {
                left++;
            }
        }
    }
    
    a[left] = pivot;
    
    *k = *k + high - low;
    
    return left;
}


void quickSort_random(int *a, int low, int high, int *k) {
    if (low < high) {
        int p = partiition_random(a, low, high, k);
        
        quickSort_random(a, low, p - 1, k);
        quickSort_random(a, p + 1, high, k);
    }
}

int partiition_random(int *a, int low, int high, int *k) {
    
    srand(time(NULL));
    
    int rand = low + (std::rand() % (high - low + 1));
    
    int pivot = a[rand];
    
    swap(a[rand], a[low]);
    
    int left = low, right = high;
    bool currPointer = 1; // 0 -> left ; 1 -> right
    
    
    while (left != right) {
        
        if (currPointer == 1) {
            
            if (a[right] < pivot) {
                a[left++] = a[right];
                currPointer = 0;
            } else {
                right--;
            }
        } else if (currPointer == 0) {
        
            
            if (a[left] > pivot) {
                a[right--] = a[left];
                currPointer = 1;
            } else {
                left++;
            }
        }
    }
    
    a[left] = pivot;
    
    *k = *k + high - low;
    
    return left;
}


void quickSort_median(int *a, int low, int high, int *k) {
    if (low < high) {
        int p = partiition_median(a, low, high, k);
        
        quickSort_median(a, low, p - 1, k);
        quickSort_median(a, p + 1, high, k);
    }
}

int partiition_median(int *a, int low, int high, int *k) {
    
    int pivotNdx;
    
    int median = (low + high) / 2;
    
    int lowVal = a[low], highVal = a[high], medVal = a[median];
    
    int pivot = max(min(lowVal, medVal), min(max(lowVal, medVal),highVal));
    
    if (pivot == lowVal) {
        pivotNdx = low;
    } else if (pivot == medVal) {
        pivotNdx = median;
    } else {
        pivotNdx = high;
    }
    
    int left = low, right = high;
    bool currPointer = 1; // 0 -> left ; 1 -> right
    
    
    while (left != right) {
        
        if (currPointer == 1) {
            
            if (a[right] < pivot) {
                a[left++] = a[right];
                currPointer = 0;
            } else {
                right--;
            }
        } else if (currPointer == 0) {
        
            
            if (a[left] > pivot) {
                a[right--] = a[left];
                currPointer = 1;
            } else {
                left++;
            }
        }
    }
    
    a[left] = pivot;
    
    *k = *k + high - low;
    
    return left;
}
