/*******************************************************************************
 * Name        : unique.cpp
 * Author      : Sarah Simbulan
 * Date        : 09/27/2024
 * Description : Determining uniqueness of chars with int as bit vector.
 * Pledge      : I pledge my honor that I have abided by the Stevens Honor System.
 ******************************************************************************/
#include <iostream>
#include <cctype>

using namespace std;

bool is_all_lowercase(const string &s) {
    //returns true if all letters are lower case by comparing the ascii values
    //with 'a' and 'z'
    size_t n = s.length(); 
    for(size_t i = 0; i < n; i++) {
        if(s[i] < 'a' || s[i] > 'z') {
            return false;
        }
    }
    return true; 
    }

bool all_unique_letters(const string &s) {
    //returns true if all letters in string are unique, that is
    // no duplicates are found; false otherwise.

    unsigned int vector = 0; 
    unsigned int setter; 
    for(size_t i = 0; i < s.length(); i++) {
        setter = 1 << (s[i] - 'a'); 
        if((vector & setter) != 0) {
            return false;
            }
        vector |= setter; 
        }
    return true; 
    }

int main(int argc, char * const argv[]) {
    // reads and parses command line arguments.
    // Calls other functions to produce correct output.


    // Checks for error.
    if(argc != 2) {
        cerr << "Usage: ./unique <string>" << endl; 
        return 1; 
    }

    string s = argv[1]; 
    if (!(is_all_lowercase(s))) {
        cerr << "Error: String must contain only lowercase letters." << endl;
        return 1;
    }

    if(all_unique_letters(s)) {
        cout << "All letters are unique." << endl; 
    } else {
        cout << "Duplicate letters found." << endl; 
    }
    return 0; 
}
