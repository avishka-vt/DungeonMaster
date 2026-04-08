#include "../Common.cpp"
#include <iostream>
#include <iomanip>
#include <vector>

using namespace std; 

class Printer {
public:
    static void printMap(const vector<vector<char>>& map) {
        if (map.empty()) { 
            cout << "[Error] No map" << endl; 
            return; 
        }
        cout << endl;
        cout << "+"; 
        for (size_t i = 0; i < map[0].size(); i++) 
            cout << "-"; 
        cout << "+" << endl;
        for (const auto& row : map) { 
            cout << "|"; 
            for (char c : row) 
                cout << c; 
            cout << "|" << endl; 
        }
        cout << "+"; 
        for (size_t i = 0; i < map[0].size(); i++) 
            cout << "-"; 
        cout << "+" << endl;
        cout.flush();
    }
    
    static void printResults(const vector<Result>& results) {
        cout << endl;
        cout << "+------------+--------------+-----------+------------+" << endl;
        cout << "| Strategy   | Value (gold) | Time (ms) | Memory (KB)|" << endl;
        cout << "+------------+--------------+-----------+------------+" << endl;
        for (const auto& r : results) {
            cout << "| " << left << setw(10) << r.strategy
                      << "| " << setw(12) << r.totalValue
                      << "| " << setw(9) << r.timeMs
                      << "| " << setw(10) << r.memoryBytes / 1024
                      << "|" << endl;
        }
        cout << "+------------+--------------+-----------+------------+" << endl;
        cout.flush();
    }
};