/*******************************************************************************
 * Name        : sieve.cpp
 * Author      : Sarah Simbulan
 * Date        : 09/18/2024
 * Description : Sieve of Eratosthenes
 * Pledge      : I pledge my honor that I have abided by the Stevens Honor System.
 ******************************************************************************/
#include <cmath>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <cmath>

using namespace std;

class PrimesSieve {
public:
    PrimesSieve(int limit);

    ~PrimesSieve() {
        delete [] is_prime_;
    }

    void display_primes() const;

private:
    // Instance variables
    bool * const is_prime_;
    const int limit_;
    int num_primes_, max_prime_;

    // Method declarations
    void sieve();
    static int num_digits(int num);
};

PrimesSieve::PrimesSieve(int limit) :
        is_prime_{new bool[limit + 1]}, limit_{limit} {
    sieve();
}
/*
* Prints out the number of prime numbers up to the given number and the list of them with each line formatted to be uniform.
* 
*/
void PrimesSieve::display_primes() const {
    const int max_prime_width = num_digits(max_prime_), primes_per_row = 80 / (max_prime_width + 1);
    cout << endl << "Number of primes found: " << num_primes_ << endl; 
    cout << "Primes up to " << limit_ << ":" << endl; 
    int counter = 1; 
    if(num_primes_ <= primes_per_row) {
        
        for(int i = 2; i <= limit_; i++) {
            if (is_prime_[i]) {
                if(i == max_prime_) {
                    cout << setw(max_prime_width) << i << endl;
                }
                else {
                cout << i << " ";
            }
            }
        }
    } else {
        for(int i = 2; i <= limit_; i++) {
            if (is_prime_[i]) {
                if (i == max_prime_ || counter == primes_per_row) {
                    cout << setw(max_prime_width) << i << endl;
                    counter = 1;
                } else {
                    cout << setw(max_prime_width) << i << " ";
                    counter++;
                    }
            }
            }

    }
}
/*
* Implements Eratosthenes's Sieve 
*/
void PrimesSieve::sieve() {
    is_prime_[0] = false;
    is_prime_[1] = false; 
    for(int i = 2; i <= limit_ ; i++) {
        is_prime_[i] = true; 
    }
    for(int i = 2; i <= sqrt(limit_); i++) {
        if (is_prime_[i]) {
            for(int j = i * i; j <= limit_; j = j + i) {
                is_prime_[j] = false; 
            }
        }
    }
    num_primes_ = 0;
    max_prime_ = 0;
    for(int i = 0; i <= limit_; i++) {
        if(is_prime_[i]) {
            num_primes_++;
            max_prime_ = i; 
        }
    }
}
/*
* returns the number of digits in the given integer
*/
int PrimesSieve::num_digits(int num) {
    int counter = 0;
    int newNum = num; 
    while(newNum != 0) {
        newNum = newNum / 10;
        counter++;
    }
    return counter;
}

int main() {
    cout << "**************************** " <<  "Sieve of Eratosthenes" <<
            " ****************************" << endl; 
    cout << "Search for primes up to: ";
    string limit_str;
    cin >> limit_str;
    int limit;

    // Use stringstream for conversion. Don't forget to #include <sstream>
    istringstream iss(limit_str);

    // Check for error.
    if ( !(iss >> limit) ) {
        cerr << "Error: Input is not an integer." << endl;
        return 1;
    }
    if (limit < 2) {
        cerr << "Error: Input must be an integer >= 2." << endl;
        return 1;
    }

    // TODO: write code that uses your class to produce the desired output.
    PrimesSieve sieve1(limit);
    sieve1.display_primes();
    return 0;
}



    cout << static_cast<char>(i + 65) << " -> " << static_cast<char>(j+ 65) << ", distance: ";

    if (dist_[i][j] == LONG_MAX) { 
        cout << "infinity, path: none";
        return;
    } else if (dist_[i][j] == 0) {
        cout << dist_[i][j] << ", path: " << static_cast<char>(i + 65); 
        return;
    } else {
        cout << dist_[i][j] << ", path: "; 
    }
    cout << static_cast<char>(i + 65) << " -> ";
    vector<char> path; 
    helper(i, j, path); 
    for(size_t k = 0; k < path.size(); k) {
        cout << path[k-1] << " -> "; 
    }
    cout << static_cast<char>(j + 65); 