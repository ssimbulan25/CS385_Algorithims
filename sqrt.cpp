/*******************************************************************************
* Filename: sqrt.cpp
* Author : Sarah Simbulan
* Version : 1.0
* Date : 09/11/2024
* Description: Square root function
* Pledge : I pledge my honor that I have abided by the Stevens Honor System.
******************************************************************************/

#include <iostream>
#include <sstream>
#include <iomanip>
#include <limits>
#include <math.h>
using namespace std;

// Square root function takes a double value and uses Newton's method to return its square root
double sqrt(double num, double epsilon) {
    // Returns error messages for negative values passed
    if(num < 0) {
        return numeric_limits<double>::quiet_NaN();
    // Handles special cases of 1 and 0
    } else if (num == 1 || num == 0) {
        return num; 
    }
    double last = num; 
    double next = (last + num / last) / 2;
    double difference = fabs(last - next);
    while (difference > epsilon) {
        last = next; 
        next = (last + num / last) / 2;
        difference = fabs(last - next);
        }
    return next; 
    }

int main(int argc, char* argv[]) {
    istringstream iss; 
    double m, n; 
    // Ensures proper arguments are passed 
    if (argc == 2) {
        iss.str(argv[1]); 
        n = 1e-7;
        if(!(iss >> m)) {
            cerr << "Error: Value argument must be a double." << endl;
            return 1;
        }
    } else if (argc == 3) {
        iss.str(argv[1]); 
        if(!(iss >> m)) {
            cerr << "Error: Value argument must be a double." << endl;
            return 1;
        }
        iss.clear();
        iss.str(argv[2]); 
        if (!(iss >> n) || n <= 0) {  
            cerr << "Error: Epsilon argument must be a positive double." << endl;
            return 1;  
        } 
        } else {
            cerr << "Usage: " << argv[0] << " <value> [epsilon]" << endl;
            return 1;
        } 
        cout << fixed << setprecision(8) << sqrt(m,n) << endl; 
        return 0;
    }
    

    
