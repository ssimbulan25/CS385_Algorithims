/*******************************************************************************
 * Name        : stairclimber.cpp
 * Author      : Sarah Simbulan
 * Date        : 10/03/2024 
 * Description : Lists the number of ways to climb n stairs.
 * Pledge      : I pledge my honor that I have abided by the Stevens Honor System.
 ******************************************************************************/
#include <iostream>
#include <vector>
#include <algorithm>
#include <sstream>
#include <iomanip>

using namespace std;

vector< vector<int> > get_ways(int num_stairs) {
    // return a vector of vectors of ints representing
    // the different combinations of ways to climb num_stairs
    // stairs, moving up either 1, 2, or 3 stairs at a time.
    if (num_stairs <= 0) {
        return {{}};
    }
    vector <vector<int>> ways; 
    for(int i = 1; i < 4; i++){
        if (num_stairs >= i) {
        vector <vector<int>> result = get_ways(num_stairs - i);
        for (size_t j = 0; j < result.size(); j++) {
            result[j].insert(result[j].begin(), i); 
            ways.push_back(result[j]); 
        }
        }
    }
    return ways;
}

void display_ways(const vector< vector<int> > &ways) {
    // displays the ways to climb stairs by iterating over
    // the vector of vectors and printing each combination. 
    int width = 0; 
    int num = ways.size(); 
    while(num != 0) {
        num = num / 10;
        width++;
    }
    
    for(size_t i = 0; i < ways.size(); i++) {
        cout << setw(width) << i + 1 << ". [";
        for(size_t j = 0; j < ways[i].size() - 1; j++) {
            cout << ways[i][j] << ", ";
        }
        cout << ways[i][ways[i].size() - 1] << "]" << endl;
    }
}

int main(int argc, char * const argv[]) {
    if(argc != 2) {
        cerr << "Usage: ./stairclimber <number of stairs>" << endl; 
        return 1; 
    }
    int stairs; 
    istringstream iss; 
    iss.str(argv[1]); 
    if(!(iss >> stairs)) {
        cerr << "Error: Number of stairs must be a positive integer." << endl; 
        return 1; 
    }
    if(stairs <= 0) {
        cerr << "Error: Number of stairs must be a positive integer." << endl; 
        return 1; 
    }
    if(get_ways(stairs).size() == 1) {
        cout << get_ways(stairs).size() << " way to climb 1 stair." << endl;
    } else {
        cout << get_ways(stairs).size() << " ways to climb " << stairs << " stairs." << endl;
    }
    display_ways(get_ways(stairs)); 
    return 0; 
}
