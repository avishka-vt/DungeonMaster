#ifndef COMMON_CPP
#define COMMON_CPP

#include <string>
#include <vector>
#include <chrono>
using namespace std; 

struct Item {
    string id;
    string name;
    int weight;
    int value;
    string type;
};

struct Result {
    int totalValue = 0;
    int totalWeight = 0;
    double timeMs = 0.0;
    long memoryBytes = 0;
    vector<Item> selectedItems;
    string strategy = "";
};

class GameState {
public:
    vector<Item> availableLoot;
    vector<vector<char>> dungeonMap;
    int playerCapacity;
    int playerX, playerY;
    int endX, endY;  
    
    GameState() { 
        playerCapacity=20; 
        playerX=0; 
        playerY=0; 
        endX=0; 
        endY=0;
    }
};

class Timer {
    chrono::high_resolution_clock::time_point start, end;
public:
    void startTimer() { 
        start = chrono::high_resolution_clock::now(); 
    }
    void stopTimer() { 
        end = chrono::high_resolution_clock::now(); 
    }
    double getElapsedMs() {
        return chrono::duration_cast<chrono::microseconds>(end - start).count() / 1000.0;
    }
};

#endif