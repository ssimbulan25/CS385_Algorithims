/*******************************************************************************
* Filename: waterjugpuzzle.cpp
* Author : Sarah Simbulan
* Version : 1.0
* Date : 10/18/2024
* Description: solves the water jug puzzle
* Pledge : I pledge my honor that I have abided by the Stevens Honor System.
******************************************************************************/

#include <iostream>
#include <sstream>
#include <queue>
#include <vector>
using namespace std;
// Struct to represent state of water in the jugs.
struct State {
    int a, b, c;
    string directions;
    State *parent;
    State(int _a, int _b, int _c, string _directions = "") :
    a{_a}, b{_b}, c{_c}, directions{_directions}, parent{nullptr} { }
    // String representation of state in tuple form.
    string to_string() {
        ostringstream oss;
        oss << "(" << a << ", " << b << ", " << c << ")";
        return oss.str();
    }
};
// does transfer from C to A
State* transfer1(State* current, int capA) {
    int a = (*current).a;
    int b = (*current).b;
    int c = (*current).c; 
    int tempA;
    int tempB = b;
    int tempC; 
    string msg;
    if(a + c > capA) {
        tempA = capA;
        tempC = c - (capA - a);
    } else{
        tempA = c + a; 
        tempC = 0;
    }
    if(c - tempC == 1) {
        msg = "Pour 1 gallon from C to A. ";
    } else {
        msg = "Pour " + to_string(c - tempC) + " gallons from C to A. ";
    }
    State* result = new State(tempA, tempB, tempC, msg);
    (*result).parent = current;
    return result; 
}
// does transfer from B to A
State* transfer2(State* current, int capA) {
    int a = (*current).a;
    int b = (*current).b;
    int c = (*current).c; 
    int tempA;
    int tempB;
    int tempC = c;
    string msg;
    if(a + b > capA) {
        tempA = capA;
        tempB = b - (capA - a);
    } else{
        tempA = b + a; 
        tempB = 0;
    }
    if(b - tempB == 1) {
        msg = "Pour 1 gallon from B to A. ";
    } else {
        msg = "Pour " + to_string(b - tempB) + " gallons from B to A. ";
    }
    State* result = new State(tempA, tempB, tempC, msg);
    (*result).parent = current;
    return result; 
}
// does transfer from C to B
State* transfer3(State* current, int capB) {
    int a = (*current).a;
    int b = (*current).b;
    int c = (*current).c; 
    int tempA = a;
    int tempB;
    int tempC; 
    string msg;
    if(b + c > capB) {
        tempB = capB; 
        tempC = c - (capB - b);
    } else{
        tempB = c + b; 
        tempC = 0;
    }
    if(c - tempC == 1) {
        msg = "Pour 1 gallon from C to B. ";
    } else {
        msg = "Pour " + to_string(c - tempC) + " gallons from C to B. ";
    }
    State* result = new State(tempA, tempB, tempC, msg);
    (*result).parent = current;
    return result; 
}
// does transfer from A to B
State* transfer4(State* current, int capB) {
    int a = (*current).a;
    int b = (*current).b;
    int c = (*current).c; 
    int tempA;
    int tempB;
    int tempC = c;
    string msg;
    if(a + b > capB) {
        tempB = capB;
        tempA = a - (capB - b);
    } else{
        tempA = 0; 
        tempB = a + b;
    }
    if(a - tempA == 1) {
        msg = "Pour 1 gallon from A to B. ";
    } else {
        msg = "Pour " + to_string(a - tempA) + " gallons from A to B. ";
    }
    State* result = new State(tempA, tempB, tempC, msg);
    (*result).parent = current;
    return result;
}
// does trasnfer from B to C
State* transfer5(State* current, int capC) {
    int a = (*current).a;
    int b = (*current).b;
    int c = (*current).c; 
    int tempA = a;
    int tempB;
    int tempC;
    string msg;
    if(c + b > capC) {
        tempB = b - (capC - c);
        tempC = capC;
    } else{
        tempB = 0; 
        tempC = c + b;
    }
    if(b - tempB == 1) {
        msg = "Pour 1 gallon from B to C. ";
    } else {
        msg = "Pour " + to_string(b - tempB) + " gallons from B to C. ";
    }
    State* result = new State(tempA, tempB, tempC, msg);
    (*result).parent = current;

    return result;
}
// does transfer from A to C
State* transfer6(State* current, int capC) {
    int a = (*current).a;
    int b = (*current).b;
    int c = (*current).c; 
    int tempA;
    int tempB = b;
    int tempC;
    string msg;
    if(c + a > capC) {
        tempA = a - (capC - c);
        tempC = capC;
    } else{
        tempA = 0; 
        tempC = c + a;
    }
    if(a - tempA == 1) {
        msg = "Pour 1 gallon from A to C. ";
    } else {
        
        msg = "Pour " + to_string(a - tempA) + " gallons from A to C. ";
    }
    State* result = new State(tempA, tempB, tempC, msg);
    result->parent = current;
    return result;
}
// takes the vector of results and prints each state with the correct string describing the transfer
void printResult(vector<State*> results) {
    if((*(results[0])).to_string() == "(-1, -1, -1)") {
        cout << "No solution." << endl;
        delete results[0];
    } else {
        cout << "Initial state. " << (*(results[0])).to_string() << endl;
        delete results[0];
        for(size_t i = 1; i < results.size(); i++) {
            cout << (*(results[i])).directions << (*(results[i])).to_string() << endl; 
            delete results[i]; 
        }
    }

}

/*
takes 6 integers and uses breadth first search to find the final solution of the water jug puzzle
*/
void bfs(int capA, int capB, int capC, int A, int B, int C) {
    State* initial = new State(0, 0 , capC); 
    State last(A, B, C); 
    State* current;
    queue<State*> toCheck; 
    vector<State*> result;
    toCheck.push(initial); 
    State*** visited = new State**[capA + 1]; 
    for(int i = 0; i <= capA; i++) {
        visited[i] = new State*[capB + 1]; 
        for(int j = 0; j<=capB; j++) {
            visited[i][j] = nullptr;
        }
    }
    while(toCheck.size()!= 0) {
        current = toCheck.front();
        toCheck.pop();
        if((*current).to_string() == last.to_string()) {
            result.push_back(current);
            State* temp = current->parent;
            while(temp != nullptr) {
                result.insert(result.begin(), temp);
                visited[temp->a][temp->b] = nullptr;
                temp = temp->parent;
            }
            for(int i = 0; i <= capA; i++) { 
                for(int j = 0; j<=capB; j++) {
                    if(visited[i][j] == nullptr) {
                        continue;
                    }
                    delete visited[i][j];
                }
                delete[] visited[i];
            }
            delete[] visited;
            while(toCheck.size() != 0) {
                delete toCheck.front();
                toCheck.pop();
            }
            printResult(result);
            return;
        }
        if(visited[current->a][current->b] != nullptr) {
            delete current;
            continue;
        }
        visited[current->a][current->b] = current;
        toCheck.push(transfer1(current, capA));
        toCheck.push(transfer2(current, capA));
        toCheck.push(transfer3(current, capB));
        toCheck.push(transfer4(current, capB));
        toCheck.push(transfer5(current, capC));
        toCheck.push(transfer6(current, capC));
    }
    
    for(int i = 0; i <= capA; i++) { 
        for(int j = 0; j<=capB; j++) {
            if(visited[i][j] == nullptr) {
                continue;
                    }
            delete visited[i][j];
        }
        delete[] visited[i];
    }
    delete[] visited;
    State* noSolution = new State(-1, -1, -1);
    result.push_back(noSolution);
    printResult(result);
}


int main(int argc, char* argv[]) {
    int capA, capB, capC, A, B, C;
    istringstream iss;
    if(argc != 7) {
        cerr << "Usage: ./waterjugpuzzle <cap A> <cap B> <cap C> <goal A> <goal B> <goal C>" << endl;
        return 1;
    }
    iss.str(argv[1]);
    if(!(iss >> capA) || capA <= 0) {
        cerr << "Error: Invalid capacity " << '\'' << argv[1] << '\'' << " for jug A." << endl;
        return 1;
    }
    iss.clear();
    iss.str(argv[2]);
    if(!(iss >> capB)|| capB <= 0) {
        cerr << "Error: Invalid capacity " << '\'' << argv[2] << '\'' << " for jug B." << endl;
        return 1;
    }
    iss.clear();
    iss.str(argv[3]);
    if(!(iss >> capC)|| capC <= 0) {
        cerr << "Error: Invalid capacity " << '\'' << argv[3] << '\'' << " for jug C." << endl;
        return 1;
    }
    iss.clear();
    iss.str(argv[4]);
    if(!(iss >> A)|| A < 0) {
        cerr << "Error: Invalid goal " << '\'' << argv[4] << '\'' << " for jug A." << endl;
        return 1;
    }
    iss.clear();
    iss.str(argv[5]);
    if(!(iss >> B)|| B < 0) {
        cerr << "Error: Invalid goal " << '\'' << argv[5] << '\'' << " for jug B." << endl;
        return 1;
    }
    iss.clear();
    iss.str(argv[6]);
    if(!(iss >> C)|| C < 0) {
        cerr << "Error: Invalid goal " << '\'' << argv[6] << '\'' << " for jug C." << endl;
        return 1;
    }
    if(A > capA) { 
        cerr << "Error: Goal cannot exceed capacity of jug A." << endl;
        return 1;
    }
    if(B > capB) {
        cerr << "Error: Goal cannot exceed capacity of jug B." << endl;
        return 1;
    }
    if(C > capC) {
        cerr << "Error: Goal cannot exceed capacity of jug C." << endl;
        return 1;
    }
    if(A + B + C != capC){
        cerr << "Error: Total gallons in goal state must be equal to the capacity of jug C." << endl;
        return 1;
    }
    
    bfs(capA, capB, capC, A, B, C);
    return 0; 
}




