#ifndef PRINTER_CPP
#define PRINTER_CPP

#include "../Common.cpp"
#include <iostream>
#include <iomanip>
#include <vector>

using namespace std;

class Printer {
public:
    static void printMap(const vector<vector<char>>& map) {
        if (map.empty()) { cout << "[Error] No map to display" << endl; return; }
        cout << "\n+"; for (size_t i = 0; i < map[0].size(); i++) cout << "-"; cout << "+" << endl;
        for (const auto& row : map) {
            cout << "|"; for (char c : row) cout << c; cout << "|" << endl;
        }
        cout << "+"; for (size_t i = 0; i < map[0].size(); i++) cout << "-"; cout << "+" << endl;
    }
    static void printResults(const vector<Result>& results) {
        cout << "\n+------------+--------------+-----------+" << endl;
        cout << "| Strategy   | Value (gold) | Time (ms) |" << endl;
        cout << "+------------+--------------+-----------+" << endl;
        for (const auto& r : results) {
            cout << "| " << left << setw(10) << r.strategy
                 << "| " << setw(12) << r.totalValue
                 << "| " << setw(9) << r.timeMs << "|" << endl;
        }
        cout << "+------------+--------------+-----------+" << endl;
    }
};

#endif // PRINTER_CPP