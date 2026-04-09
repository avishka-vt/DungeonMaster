#include "Common.cpp"
#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

class Menu {
private:
    GameState &state;

    // Get current inventory weight (linear scan - no hashing)
    int getCurrentWeight() {
        int total = 0;
        for (const auto& item : state.inventory) {
            total += item.weight;
        }
        return total;
    }

    // Get current inventory value
    int getCurrentValue() {
        int total = 0;
        for (const auto& item : state.inventory) {
            total += item.value;
        }
        return total;
    }

    // Collect loot at position (called after player moves)
    void collectLootAt(int x, int y, char marker) {
        cout << "\n[Room] Found loot! Searching for item..." << endl;
        
        // Search through availableLoot for item at this position
        bool found = false;
        for (auto& item : state.availableLoot) {
            if (item.roomX == x && item.roomY == y && !item.collected) {
                found = true;
                int currentWeight = getCurrentWeight();
                
                // Check capacity before collecting
                if (currentWeight + item.weight <= state.playerCapacity) {
                    // Auto-collect
                    state.inventory.push_back(item);
                    item.collected = true;
                    state.currentProfit += item.value;
                    state.itemsCollected++;
                    
                    cout << "  [OK] Collected: " << item.name 
                         << " (+ " << item.value << "g, " << item.weight << "kg)" << endl;
                    
                    // Clear loot marker from map
                    state.dungeonMap[x][y] = '.';
                } else {
                    cout << "  [Warning] Cannot collect " << item.name 
                         << " - over capacity! (Need " << item.weight << "kg, have " 
                         << (state.playerCapacity - currentWeight) << "kg free)" << endl;
                }
                break;
            }
        }
        
        if (!found) {
            cout << "  [Warning] No item found at this position! Clearing marker..." << endl;
            state.dungeonMap[x][y] = '.';
        }
    }

    // Display game status
    void displayStatus() {
        cout << "\n+----------------------------------------------------+" << endl;
        cout << "| Level: " << state.currentLevel 
             << " | Profit: " << getCurrentValue() << "/" << state.targetProfit
             << " | Weight: " << getCurrentWeight() << "/" << state.playerCapacity << "kg |" << endl;
        cout << "+----------------------------------------------------+" << endl;
    }

public:
    Menu(GameState &s) : state(s) {}

    void run() {
        bool running = true;
        while (running) {
            cout << "\n========== MAIN MENU ==========" << endl;
            cout << "1. Generate Dungeon (Divide & Conquer)" << endl;
            cout << "2. Optimize Loot (Greedy)" << endl;
            cout << "3. Optimize Loot (Dynamic Programming)" << endl;
            cout << "4. Solve Maze (Backtracking)" << endl;
            cout << "5. Compare Greedy vs DP" << endl;
            cout << "6. Play Maze (Manual)" << endl;
            cout << "7. Show Inventory" << endl;
            cout << "0. Exit" << endl;
            cout << "===============================" << endl;
            cout << "> ";

            int choice;
            cin >> choice;

            switch (choice) {
            case 1:
                handleMapGen();
                break;
            case 2:
                handleGreedy();
                break;
            case 3:
                handleDP();
                break;
            case 4:
                handleMaze();
                break;
            case 5:
                handleComparison();
                break;
            case 6:
                handlePlay();
                break;
            case 7:
                showInventory();
                break;
            case 0:
                cout << "Goodbye!" << endl;
                running = false;
                break;
            default:
                cout << "Invalid choice!" << endl;
            }
<<<<<<< HEAD
        }
    }

    void handleMapGen() {
        cout << "\n--- Divide & Conquer: Map Generation ---" << endl;

        int width, height;

        cout << "Enter map width: ";
        cin >> width;

        cout << "Enter map height: ";
        cin >> height;
        
        if (width < 10 || height < 10) {
            cout << "[Error] Minimum size is 10x10 for proper dungeon!" << endl;
            return;
        }

        // Reset state for new level
        state.inventory.clear();
        state.currentProfit = 0;
        state.itemsCollected = 0;
        
        // Reset collected flag on all items
        for (auto& item : state.availableLoot) {
            item.collected = false;
        }

        DivideConquer::generateMap(state, width, height);
        assignLoot(state);
        Printer::printMap(state.dungeonMap);
    }

    void handleGreedy() {
        cout << "\n--- Greedy Algorithm: Knapsack ---" << endl;
        cout << "Player Capacity: " << state.playerCapacity << " kg" << endl;
        Result result = Greedy::solve(state);
        cout << "\n    Selected Items:" << endl;
        for (const auto &item : result.selectedItems) {
            cout << "   - " << item.name << " (Weight: " << item.weight
                 << "kg, Value: " << item.value << " gold)" << endl;
        }
        cout << "\n    Results:" << endl;
        cout << "   Total Value: " << result.totalValue << " gold" << endl;
        cout << "   Total Weight: " << result.totalWeight << " kg" << endl;
        cout << "   Time: " << result.timeMs << " ms" << endl;
    }

    void handleDP() {
        cout << "\n--- Dynamic Programming: Knapsack ---" << endl;
        cout << "Player Capacity: " << state.playerCapacity << " kg" << endl;
        Result result = DynamicProgramming::solve(state);
        cout << "\n Selected Items:" << endl;
        for (const auto &item : result.selectedItems) {
            cout << "   - " << item.name << " (Weight: " << item.weight
                 << "kg, Value: " << item.value << " gold)" << endl;
        }
        cout << "\n Results:" << endl;
        cout << "   Total Value: " << result.totalValue << " gold" << endl;
        cout << "   Total Weight: " << result.totalWeight << " kg" << endl;
        cout << "   Time: " << result.timeMs << " ms" << endl;
    }

    void handleMaze() {
        cout << "\n--- Backtracking: Maze Solver ---" << endl;

        if (state.dungeonMap.size() == 0) {
            cout << "[Error] No map generated!" << endl;
            cout << "[Info] Please use Option 1 first to generate a dungeon." << endl;
            return;
        }

        cout << "[Info] Solving GENERATED map from Divide & Conquer" << endl;
        cout << "[Info] Map Size: " << state.dungeonMap.size() << "x"
             << state.dungeonMap[0].size() << endl;
        cout << "[Info] Start: (1,1), End: (" << state.endX << ","
             << state.endY << ")" << endl;

        Result result = Backtracking::solveMaze(state);

        cout << "\n[Stats] Performance:" << endl;
        cout << "   Time: " << result.timeMs << " ms" << endl;
        cout << "   Memory: " << result.memoryBytes / 1024 << " KB" << endl;
    }

    void handleComparison() {
        cout << "\n--- Greedy vs Dynamic Programming ---" << endl;
        cout << "Player Capacity: " << state.playerCapacity << " kg" << endl;
        cout << "Available Items: " << state.availableLoot.size() << endl;
        Result greedyRes = Greedy::solve(state);
        Result dpRes = DynamicProgramming::solve(state);
        cout << "\n Comparison:" << endl;
        cout << "   Greedy Value: " << greedyRes.totalValue << " gold ("
             << greedyRes.timeMs << " ms)" << endl;
        cout << "   DP Value: " << dpRes.totalValue << " gold (" << dpRes.timeMs
             << " ms)" << endl;
        cout << "   Difference: " << (dpRes.totalValue - greedyRes.totalValue)
             << " gold" << endl;
        vector<Result> results = {greedyRes, dpRes};
        Printer::printResults(results);
    }

    void handlePlay() {
        cout << "\n--- Play Maze ---" << endl;
        cout << "[INFO] Collect loot (1-9, H), reach exit 'E' with target profit!" << endl;
        cout << "[INFO] Target: " << state.targetProfit << " gold" << endl;
        cout << "[INFO] You CANNOT collect all items - capacity is limited!" << endl;
        cout << "Press Enter to continue...";
        cin.ignore();
        cin.get();

        if (state.dungeonMap.empty()) {
            cout << "[Error] Generate maze first!" << endl;
            return;
        }

        int x = state.playerX;
        int y = state.playerY;
        char move;

        while (true) {
            // Clear screen
            #ifdef _WIN32
                system("cls");
            #else
                system("clear");
            #endif

            displayStatus();

            // Print map with player
            for (int i = 0; i < state.dungeonMap.size(); i++) {
                for (int j = 0; j < state.dungeonMap[0].size(); j++) {
                    if (i == x && j == y)
                        cout << 'P';
                    else
                        cout << state.dungeonMap[i][j];
                }
                cout << endl;
            }

            // Check win condition
            int currentValue = getCurrentValue();
            if (x == state.endX && y == state.endY) {
                if (currentValue >= state.targetProfit) {
                    cout << "\n[SUCCESS] LEVEL COMPLETE!" << endl;
                    cout << "Profit: " << currentValue << " / " << state.targetProfit << endl;
                    cout << "Items collected: " << state.itemsCollected << endl;
                    break;
                } else {
                    cout << "\n[Warning] Exit reached but target profit not met!" << endl;
                    cout << "Need: " << (state.targetProfit - currentValue) << " more gold" << endl;
                    cout << "Keep exploring or retry level!" << endl;
                }
            }

            // Check if over capacity
            int currentWeight = getCurrentWeight();
            if (currentWeight > state.playerCapacity) {
                cout << "\n[Warning] OVERLOADED! Weight: " << currentWeight 
                     << "/" << state.playerCapacity << " kg" << endl;
                cout << "You must drop items to continue! (Not implemented yet)" << endl;
            }

            cout << "\nMove (W/A/S/D, I=Inventory, Q=Quit): ";
            cin >> move;

            int newX = x, newY = y;

            if (move == 'w' || move == 'W')
                newX--;
            else if (move == 's' || move == 'S')
                newX++;
            else if (move == 'a' || move == 'A')
                newY--;
            else if (move == 'd' || move == 'D')
                newY++;
            else if (move == 'i' || move == 'I') {
                showInventory();
                cout << "Press Enter to continue...";
                cin.ignore();
                cin.get();
                continue;
            }
            else if (move == 'q' || move == 'Q')
                break;

            // Check valid move
            if (newX >= 0 && newX < state.dungeonMap.size() && 
                newY >= 0 && newY < state.dungeonMap[0].size()) {
                
                char cell = state.dungeonMap[newX][newY];
                
                if (cell != '#') {
                    // Move player FIRST
                    x = newX;
                    y = newY;
                    state.playerX = x;
                    state.playerY = y;
                    
                    // THEN collect loot at NEW position
                    if (cell >= '1' && cell <= '9') {
                        collectLootAt(x, y, cell);
                    } else if (cell == 'H') {
                        collectLootAt(x, y, 'H');
                    }
                } 
            } 
            
        }
    }

    void showInventory() {
        cout << "\n========== INVENTORY ==========" << endl;
        cout << "Capacity: " << getCurrentWeight() << " / " 
             << state.playerCapacity << " kg" << endl;
        cout << "Profit: " << getCurrentValue() << " / " 
             << state.targetProfit << " gold (target)" << endl;
        cout << "Items: " << state.inventory.size() << endl;
        
        if (state.inventory.empty()) {
            cout << "[Empty]" << endl;
        } else {
            cout << "+----------------+--------+-------+" << endl;
            cout << "| Name           | Weight | Value |" << endl;
            cout << "+----------------+--------+-------+" << endl;
            for (const auto& item : state.inventory) {
                cout << "| " << item.name 
                     << " | " << item.weight << "kg   | " << item.value << "g  |" << endl;
            }
            cout << "+----------------+--------+-------+" << endl;
        }
    }
};
=======
        }
    }

    void handleMapGen() {
        cout << "\n--- Divide & Conquer: Map Generation ---" << endl;

        int width, height;

        cout << "Enter map width: ";
        cin >> width;

        cout << "Enter map height: ";
        cin >> height;
        
        if (width < 10 || height < 10) {
            cout << "[Error] Minimum size is 10x10 for proper dungeon!" << endl;
            return;
        }

        // Reset state for new level
        state.inventory.clear();
        state.currentProfit = 0;
        state.itemsCollected = 0;
        
        // Reset collected flag on all items
        for (auto& item : state.availableLoot) {
            item.collected = false;
        }

        DivideConquer::generateMap(state, width, height);
        assignLoot(state);
        Printer::printMap(state.dungeonMap);
    }

    void handleGreedy() {
        cout << "\n--- Greedy Algorithm: Knapsack ---" << endl;
        cout << "Player Capacity: " << state.playerCapacity << " kg" << endl;
        Result result = Greedy::solve(state);
        cout << "\n    Selected Items:" << endl;
        for (const auto &item : result.selectedItems) {
            cout << "   - " << item.name << " (Weight: " << item.weight
                 << "kg, Value: " << item.value << " gold)" << endl;
        }
        cout << "\n    Results:" << endl;
        cout << "   Total Value: " << result.totalValue << " gold" << endl;
        cout << "   Total Weight: " << result.totalWeight << " kg" << endl;
        cout << "   Time: " << result.timeMs << " ms" << endl;
    }

    void handleDP() {
        cout << "\n--- Dynamic Programming: Knapsack ---" << endl;
        cout << "Player Capacity: " << state.playerCapacity << " kg" << endl;
        Result result = DynamicProgramming::solve(state);
        cout << "\n Selected Items:" << endl;
        for (const auto &item : result.selectedItems) {
            cout << "   - " << item.name << " (Weight: " << item.weight
                 << "kg, Value: " << item.value << " gold)" << endl;
        }
        cout << "\n Results:" << endl;
        cout << "   Total Value: " << result.totalValue << " gold" << endl;
        cout << "   Total Weight: " << result.totalWeight << " kg" << endl;
        cout << "   Time: " << result.timeMs << " ms" << endl;
    }

    void handleMaze() {
        cout << "\n--- Backtracking: Maze Solver ---" << endl;

        if (state.dungeonMap.size() == 0) {
            cout << "[Error] No map generated!" << endl;
            cout << "[Info] Please use Option 1 first to generate a dungeon." << endl;
            return;
        }

        cout << "[Info] Solving GENERATED map from Divide & Conquer" << endl;
        cout << "[Info] Map Size: " << state.dungeonMap.size() << "x"
             << state.dungeonMap[0].size() << endl;
        cout << "[Info] Start: (1,1), End: (" << state.endX << ","
             << state.endY << ")" << endl;

        Result result = Backtracking::solveMaze(state);

        cout << "\n[Stats] Performance:" << endl;
        cout << "   Time: " << result.timeMs << " ms" << endl;
        cout << "   Memory: " << result.memoryBytes / 1024 << " KB" << endl;
    }

    void handleComparison() {
        cout << "\n--- Greedy vs Dynamic Programming ---" << endl;
        cout << "Player Capacity: " << state.playerCapacity << " kg" << endl;
        cout << "Available Items: " << state.availableLoot.size() << endl;
        Result greedyRes = Greedy::solve(state);
        Result dpRes = DynamicProgramming::solve(state);
        cout << "\n Comparison:" << endl;
        cout << "   Greedy Value: " << greedyRes.totalValue << " gold ("
             << greedyRes.timeMs << " ms)" << endl;
        cout << "   DP Value: " << dpRes.totalValue << " gold (" << dpRes.timeMs
             << " ms)" << endl;
        cout << "   Difference: " << (dpRes.totalValue - greedyRes.totalValue)
             << " gold" << endl;
        vector<Result> results = {greedyRes, dpRes};
        Printer::printResults(results);
    }

    void handlePlay() {
        cout << "\n--- Play Maze ---" << endl;
        cout << "[INFO] Collect loot (1-9, H), reach exit 'E' with target profit!" << endl;
        cout << "[INFO] Target: " << state.targetProfit << " gold" << endl;
        cout << "[INFO] You CANNOT collect all items - capacity is limited!" << endl;
        cout << "Press Enter to continue...";
        cin.ignore();
        cin.get();

        if (state.dungeonMap.empty()) {
            cout << "[Error] Generate maze first!" << endl;
            return;
        }

        int x = state.playerX;
        int y = state.playerY;
        char move;

        while (true) {
            // Clear screen
            #ifdef _WIN32
                system("cls");
            #else
                system("clear");
            #endif

            displayStatus();

            // Print map with player
            for (int i = 0; i < state.dungeonMap.size(); i++) {
                for (int j = 0; j < state.dungeonMap[0].size(); j++) {
                    if (i == x && j == y)
                        cout << 'P';
                    else
                        cout << state.dungeonMap[i][j];
                }
                cout << endl;
            }

            // Check win condition
            int currentValue = getCurrentValue();
            if (x == state.endX && y == state.endY) {
                if (currentValue >= state.targetProfit) {
                    cout << "\n[SUCCESS] LEVEL COMPLETE!" << endl;
                    cout << "Profit: " << currentValue << " / " << state.targetProfit << endl;
                    cout << "Items collected: " << state.itemsCollected << endl;
                    break;
                } else {
                    cout << "\n[Warning] Exit reached but target profit not met!" << endl;
                    cout << "Need: " << (state.targetProfit - currentValue) << " more gold" << endl;
                    cout << "Keep exploring or retry level!" << endl;
                }
            }

            // Check if over capacity
            int currentWeight = getCurrentWeight();
            if (currentWeight > state.playerCapacity) {
                cout << "\n[Warning] OVERLOADED! Weight: " << currentWeight 
                     << "/" << state.playerCapacity << " kg" << endl;
                cout << "You must drop items to continue! (Not implemented yet)" << endl;
            }

            cout << "\nMove (W/A/S/D, I=Inventory, Q=Quit): ";
            cin >> move;

            int newX = x, newY = y;

            if (move == 'w' || move == 'W')
                newX--;
            else if (move == 's' || move == 'S')
                newX++;
            else if (move == 'a' || move == 'A')
                newY--;
            else if (move == 'd' || move == 'D')
                newY++;
            else if (move == 'i' || move == 'I') {
                showInventory();
                cout << "Press Enter to continue...";
                cin.ignore();
                cin.get();
                continue;
            }
            else if (move == 'q' || move == 'Q')
                break;

            // Check valid move
            if (newX >= 0 && newX < state.dungeonMap.size() && 
                newY >= 0 && newY < state.dungeonMap[0].size()) {
                
                char cell = state.dungeonMap[newX][newY];
                
                if (cell != '#') {
                    // Move player FIRST
                    x = newX;
                    y = newY;
                    state.playerX = x;
                    state.playerY = y;
                    
                    // THEN collect loot at NEW position
                    if (cell >= '1' && cell <= '9') {
                        collectLootAt(x, y, cell);
                    } else if (cell == 'H') {
                        collectLootAt(x, y, 'H');
                    }
                } 
            } 
            
        }
    }

    void showInventory() {
        cout << "\n========== INVENTORY ==========" << endl;
        cout << "Capacity: " << getCurrentWeight() << " / " 
             << state.playerCapacity << " kg" << endl;
        cout << "Profit: " << getCurrentValue() << " / " 
             << state.targetProfit << " gold (target)" << endl;
        cout << "Items: " << state.inventory.size() << endl;
        
        if (state.inventory.empty()) {
            cout << "[Empty]" << endl;
        } else {
            cout << "+----------------+--------+-------+" << endl;
            cout << "| Name           | Weight | Value |" << endl;
            cout << "+----------------+--------+-------+" << endl;
            for (const auto& item : state.inventory) {
                cout << "| " << item.name 
                     << " | " << item.weight << "kg   | " << item.value << "g  |" << endl;
            }
            cout << "+----------------+--------+-------+" << endl;
        }
    }
};
>>>>>>> fd88dc4e58b6368fae7e70f5c8213823882d1c58
