/*******************************************************************************
 * Name        : inversioncounter.cpp
 * Author      : Sarah Simbulan
 * Version     : 1.0
 * Date        : 11/02/2024
 * Description : Counts the number of inversions in an array.
 * Pledge      : I pledge my honor that I have abided by the Stevens Honor System.
 ******************************************************************************/
#include <iostream>
#include <algorithm>
#include <sstream>
#include <vector>
#include <cstdio>
#include <cctype>
#include <cstring>

using namespace std;

// Function prototype.
static long mergesort(int array[], int scratch[], int low, int high);
long merge(int A[], int B[], int low, int mid, int high);

/**
 * Counts the number of inversions in an array in Theta(n^2) time using two nested loops.
 */
long count_inversions_slow(int array[], int length) {
    int compare = 0;
    long counter = 0;
    for(int i = 0; i < length; i++) {
        compare = array[i];
        for(int j = i + 1; j < length; j++) {
            if(compare > array[j]) {counter++;}
        }
    }
    return counter;
}

/**
 * Counts the number of inversions in an array in Theta(n lg n) time.
 */
long count_inversions_fast(int array[], int length) {
    int* scratch = new int[length];
    long inversions = mergesort(array, scratch, 0, length - 1);
    delete[] scratch;
    return inversions;
}
/*
uses mergesort to count the number of swaps made in each recursive call
*/
static long mergesort(int array[], int scratch[], int low, int high) {
    long counter = 0;
    if(low < high){
        int mid = low + (high - low) / 2;
        counter += mergesort(array, scratch, low, mid);
        counter += mergesort(array, scratch, mid+1, high);
        counter += merge(array, scratch, low, mid, high);
        for (int i = low; i <= high; i++) {
        array[i] = scratch[i];
    }
    }
    return counter;
}
/*
takes array and merges the halves in order
 */
long merge(int A[], int B[], int low, int mid, int high) {
    int i1 = low; 
    int i2 = mid + 1;
    int i = low;
    long counter = 0;
    while(i1 <= mid && i2 <= high) {
        if(A[i1] <= A[i2]) {
            B[i] = A[i1];
            i++; 
            i1++;
        } else {
            B[i] = A[i2];
            i++;
            i2++;
            counter += (mid - i1) +1;
        }
    }
    for(; i1 <= mid; i1++) {
        B[i] = A[i1];
        i++;
    }
    for(; i2 <= high; i2++) {
        B[i] = A[i2];
        i++;
    }
    return counter;
}

int main(int argc, char *argv[]) {

    if(argc > 2) {
        cerr << "Usage: ./inversioncounter [slow]" << endl; 
        return 1; 
    }
    if(argc == 2) {
        string temp = argv[1];
        if(temp != "slow"){
        cerr << "Error: Unrecognized option " << "\'" << temp << "\'." << endl;
        return 1;
        }
    }
    
    cout << "Enter sequence of integers, each followed by a space: " << flush;

    istringstream iss;
    int value, index = 0;
    vector<int> values;
    string str;
    str.reserve(11);
    char c;
    while (true) {
        c = getchar();
        const bool eoln = c == '\r' || c == '\n';
        if (isspace(c) || eoln) {
            if (str.length() > 0) {
                iss.str(str);
                if (iss >> value) {
                    values.push_back(value);
                } else {
                    cerr << "Error: Non-integer value '" << str
                         << "' received at index " << index << "." << endl;
                    return 1;
                }
                iss.clear();
                ++index;
            }
            if (eoln) {
                break;
            }
            str.clear();
        } else {
            str += c;
        }
    }
    if(values.size() == 0) {
        cerr<< "Error: Sequence of integers not received." << endl;
        return 1;
    }
    if(argc == 1) {
        cout << "Number of inversions (fast): " << count_inversions_fast(&values[0], values.size()) << endl;
    } else {
        cout << "Number of inversions (slow): " << count_inversions_slow(&values[0], values.size()) << endl;
    }

    return 0;
}
