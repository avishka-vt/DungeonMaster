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
    std::vector<Item> availableLoot;
    std::vector<std::vector<char>> dungeonMap;
    int playerCapacity;
    int playerX, playerY;
    int endX, endY;  // ← ADD THESE TWO LINES
    
    GameState() : playerCapacity(20), playerX(0), playerY(0), endX(0), endY(0) {}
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