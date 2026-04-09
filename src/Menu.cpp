#include "Common.cpp"
#include <iostream>
#include <vector>

using namespace std;

class Menu {
private:
  GameState &state;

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

    int width, height;

    cout << "Enter map width: ";
    cin >> width;

    cout << "Enter map height: ";
    cin >> height;
    if (width < 10 || height < 10) {
      cout << "[Error] Minimum size is 10x10 for proper dungeon!" << endl;
      return;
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
    std::cout << "\n--- Backtracking: Maze Solver ---" << std::endl;

    if (state.dungeonMap.size() == 0) {
      std::cout << "[Error] No map generated!" << std::endl;
      std::cout << "[Info] Please use Option 1 first to generate a dungeon."
                << std::endl;
      return;
    }

    std::cout << "[Info] Solving GENERATED map from Divide & Conquer"
              << std::endl;
    std::cout << "[Info] Map Size: " << state.dungeonMap.size() << "x"
              << state.dungeonMap[0].size() << std::endl;
    std::cout << "[Info] Start: (1,1), End: (" << state.endX << ","
              << state.endY << ")" << std::endl;

    Result result = Backtracking::solveMaze(state);

    std::cout << "\n[Stats] Performance:" << std::endl;
    std::cout << "   Time: " << result.timeMs << " ms" << std::endl;
    std::cout << "   Memory: " << result.memoryBytes / 1024 << " KB"
              << std::endl;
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

    if (state.dungeonMap.empty()) {
      cout << "[Error] Generate maze first!" << endl;
      return;
    }

    int x = state.playerX;
    int y = state.playerY;

    char move;

    while (true) {
      system("cls"); // use "clear" for Linux/Mac

      // Print map with player
      for (int i = 0; i < state.dungeonMap.size(); i++) {
        for (int j = 0; j < state.dungeonMap[0].size(); j++) {
          if (i == x && j == y)
            cout << 'P'; // Player
          else
            cout << state.dungeonMap[i][j];
        }
        cout << endl;
      }

      // Win condition
      if (x == state.endX && y == state.endY) {
        cout << "\n You reached the exit!" << endl;
        break;
      }

      cout << "\nMove (W/A/S/D, Q to quit): ";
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
      else if (move == 'q' || move == 'Q')
        break;

      // Check valid move
      if (newX >= 0 && newX < state.dungeonMap.size() && newY >= 0 &&
          newY < state.dungeonMap[0].size() &&
          state.dungeonMap[newX][newY] != '#') {

        x = newX;
        y = newY;
      }
    }
  }
};
