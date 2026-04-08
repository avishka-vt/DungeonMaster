#include <iostream>
#include <vector>
#include <string>
#include <chrono>
#include <fstream>
#include <sstream>
#include <iomanip>
#include <algorithm>
#include <climits>

#include "Common.cpp"

#include "algorithms/DivideConquer.cpp"
#include "algorithms/Greedy.cpp"
#include "algorithms/DynamicProgramming.cpp"
#include "algorithms/Backtracking.cpp"

#include "utils/FileIO.cpp"
#include "utils/Printer.cpp"

#include "Menu.cpp"

using namespace std; 

int main() {
    cout << "========================================" << endl;
    cout << "    DUNGEONMASTER ALGORITHM SUITE " << endl;
    cout << "========================================" << endl;
    
    GameState state;
    
    FileIO::loadItems("data/items.csv", state.availableLoot);
    
    
    cout << " Loaded map: " << state.dungeonMap.size() << "x" 
              << (state.dungeonMap.size() > 0 ? state.dungeonMap[0].size() : 0) << endl;
    
    Menu menu(state);
    menu.run();
    
    return 0;
}


/*  to run: 
del *.exe
g++ -std=c++17 -o DungeonMaster.exe src/main.cpp
DungeonMaster.exe */