#ifndef COMMON_CPP
#define COMMON_CPP

#include <string>
#include <vector>
#include <chrono>
#include <unordered_map>

struct Item {
    std::string id;
    std::string name;
    int weight;
    int value;
    std::string type;
    int roomX, roomY;
    bool collected;
};

struct Result {
    int totalValue = 0;
    int totalWeight = 0;
    double timeMs = 0.0;
    long memoryBytes = 0;
    std::vector<Item> selectedItems;
    std::vector<std::pair<int,int>> path;
    std::string strategy = "";
    std::unordered_map<std::string, double> collectAmounts; // itemId -> exact weight to collect
};

class GameState {
public:
    std::vector<Item> availableLoot;
    std::unordered_map<std::string, Item> inventory;
    std::vector<std::vector<char>> dungeonMap;
    
    int playerCapacity;
    int playerX, playerY;
    int endX, endY;
    
    int currentLevel;
    int targetProfit;
    int itemsCollected;
    int hintPenalty = 0;
    
    bool isFractionalMode = false;
    std::unordered_map<std::string, double> fractionalAmounts; // itemId -> amount to collect
    std::vector<std::pair<int,int>> activeHintPath; // ✅ Stores coordinates of active red path
    
    GameState() : playerCapacity(50), playerX(1), playerY(1), 
                  endX(0), endY(0), currentLevel(1), 
                  targetProfit(0), itemsCollected(0), hintPenalty(0) {}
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

#endif // COMMON_CPP