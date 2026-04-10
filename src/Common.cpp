#ifndef COMMON_CPP
#define COMMON_CPP

#include <string>
#include <vector>
#include <chrono>

struct Item {
    std::string id;
    std::string name;
    int weight;
    int value;
    std::string type;
    int roomX;  // Position where item is placed
    int roomY;
    bool collected;  // Track if item has been picked up
};

struct Result {
    int totalValue = 0;
    int totalWeight = 0;
    double timeMs = 0.0;
    long memoryBytes = 0;
    std::vector<Item> selectedItems;
    std::string strategy = "";
};

class GameState {
public:
    std::vector<Item> availableLoot;      // All items in the game
    std::vector<Item> inventory;           //  Player's collected items
    std::vector<std::vector<char>> dungeonMap;
    
    int playerCapacity;
    int playerX, playerY;
    int endX, endY;
    
    // Level tracking
    int currentLevel;
    int targetProfit;
    int currentProfit;
    int itemsCollected;
    
    GameState() {
        playerCapacity=40;
        playerX=1; 
        playerY=1; 
        endX=0; 
        endY=0;
        currentLevel=1;
        targetProfit=0;
        currentProfit=0;
        itemsCollected=0;
    }
};

class Timer {
    std::chrono::high_resolution_clock::time_point start, end;
public:
    void startTimer() { start = std::chrono::high_resolution_clock::now(); }
    void stopTimer() { end = std::chrono::high_resolution_clock::now(); }
    double getElapsedMs() {
        return std::chrono::duration_cast<std::chrono::microseconds>(end - start).count() / 1000.0;
    }
};

#endif