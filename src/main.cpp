#include <iostream>
#include <vector>
#include <string>
#include <chrono>
#include <fstream>
#include <sstream>
#include <iomanip>
#include <algorithm>


#include "Common.cpp"
#include "algorithms/DivideConquer.cpp"
#include "algorithms/Greedy.cpp"
#include "algorithms/DynamicProgramming.cpp"
#include "algorithms/Backtracking.cpp"
#include "algorithms/loot_assigner.cpp"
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
    
    cout << "[OK] Loaded " << state.availableLoot.size() << " items" << endl;
    
    Menu menu(state);
    menu.run();
    
    return 0;
}
