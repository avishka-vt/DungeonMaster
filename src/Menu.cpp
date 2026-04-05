#include "Common.cpp"
#include <iostream>
#include <vector>

using namespace std; 

class Menu {
private:
    GameState& state;
    
public:
    Menu(GameState& s) : state(s) {}
    
    void run() {
        bool running = true;
        while (running) {
            cout << "\n========== MAIN MENU ==========" << endl;
            cout << "1. Generate Dungeon (Divide & Conquer)" << endl;
            cout << "2. Optimize Loot (Greedy)" << endl;
            cout << "3. Optimize Loot (Dynamic Programming)" << endl;
            cout << "4. Solve Maze (Backtracking)" << endl;
            cout << "5. Compare Greedy vs DP" << endl;
            cout << "0. Exit" << endl;
            cout << "===============================" << endl;
            cout << "> ";
            
            int choice;
            cin >> choice;
            
            switch (choice) {
                case 1: handleMapGen(); break;
                case 2: handleGreedy(); break;
                case 3: handleDP(); break;
                case 4: handleMaze(); break;
                case 5: handleComparison(); break;
                case 0: 
                    cout << "Goodbye!" << endl;
                    running = false; 
                    break;
                default: 
                    cout << "Invalid choice!" << endl;
            }
        }
    }
    
    void handleMapGen() {
        cout << "\n--- Divide & Conquer: Map Generation ---" << endl;
        DivideConquer::generateMap(state, 30, 20);
        Printer::printMap(state.dungeonMap);
    }

    void handleGreedy() {
        cout << "\n--- Greedy Algorithm: Knapsack ---" << endl;
        cout << "Player Capacity: " << state.playerCapacity << " kg" << endl;
        Result result = Greedy::solve(state);
        cout << "\n    Selected Items:" << endl;
        for (const auto& item : result.selectedItems) {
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
        for (const auto& item : result.selectedItems) {
            cout << "   - " << item.name << " (Weight: " << item.weight 
                      << "kg, Value: " << item.value << " gold)" << endl;
        }
        cout << "\n Results:" << endl;
        cout << "   Total Value: " << result.totalValue << " gold" << endl;
        cout << "   Total Weight: " << result.totalWeight << " kg" << endl;
        cout << "   Time: " << result.timeMs << " ms" << endl;
    }

    void handleMaze() {
        std::cout << "\n--- Backtracking: Maze Solver ---" << std::endl;
    
        if (state.dungeonMap.size() == 0) {
            std::cout << "[Error] No map generated!" << std::endl;
            std::cout << "[Info] Please use Option 1 first to generate a dungeon." << std::endl;
            return;
        }
    
        std::cout << "[Info] Solving GENERATED map from Divide & Conquer" << std::endl;
        std::cout << "[Info] Map Size: " << state.dungeonMap.size() << "x" << state.dungeonMap[0].size() << std::endl;
        std::cout << "[Info] Start: (1,1), End: (" << state.endX << "," << state.endY << ")" << std::endl;
    
        Result result = Backtracking::solveMaze(state);
    
        std::cout << "\n[Stats] Performance:" << std::endl;
        std::cout << "   Time: " << result.timeMs << " ms" << std::endl;
        std::cout << "   Memory: " << result.memoryBytes / 1024 << " KB" << std::endl;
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
        cout << "   DP Value: " << dpRes.totalValue << " gold (" 
                  << dpRes.timeMs << " ms)" << endl;
        cout << "   Difference: " << (dpRes.totalValue - greedyRes.totalValue) << " gold" << endl;
        vector<Result> results = {greedyRes, dpRes};
        Printer::printResults(results);
    }

};