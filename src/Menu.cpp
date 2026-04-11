#ifndef MENU_CPP
#define MENU_CPP

#include "Common.cpp"
#include <iostream>
#include <vector>
#include <algorithm>
#include <iomanip>
#include <limits>

using namespace std;

// Linear Probing Hash Table Implementation
const int MAX = 100;
int hash_table[MAX];

void initHashTable() { for(int i=0; i<MAX; i++) hash_table[i] = -1; }

int linearProbe(int hash_table[], int key) {
    int loc = key % MAX;
    if(hash_table[loc] == -1) { hash_table[loc] = key; return loc; }
    int i = (loc + 1) % MAX;
    while(i != loc) {
        if(hash_table[i] == -1) { hash_table[i] = key; return i; }
        i = (i + 1) % MAX;
    }
    cout << "Hash is full!" << endl;
    return -1;
}

class Menu {
private:
    GameState &state;

    bool hasSpecialItem() {
        for(const auto& p : state.inventory) if(p.second.type == "Special") return true;
        return false;
    }

    void displayStatus() {
        cout << "\n+----------------------------------------------------+" << endl;
        cout << "| Level: " << state.currentLevel 
             << " | Profit: " << Hashing::getTotalValue(state) << "/" << state.targetProfit
             << " | Weight: " << Hashing::getTotalWeight(state) << "/" << state.playerCapacity << "kg |" << endl;
        cout << "+----------------------------------------------------+" << endl;
    }

    void clearScreen() {
        #ifdef _WIN32
            system("cls");
        #else
            system("clear");
        #endif
    }

    void pause() {
        cout << "\nPress Enter to continue...";
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cin.get();
    }

    // ✅ Clear old red path markers, revert to space ' '
    void clearOldPath() {
        for(const auto& p : state.activeHintPath) {
            int r = p.first, c = p.second;
            if(r>=0 && r<state.dungeonMap.size() && c>=0 && c<state.dungeonMap[0].size()) {
                if(state.dungeonMap[r][c] == '!') {
                    state.dungeonMap[r][c] = ' ';
                }
            }
        }
        state.activeHintPath.clear();
    }

public:
    Menu(GameState &s) : state(s) { initHashTable(); }

    void run() {
        bool running = true;
        while (running) {
            cout << "\n========== MAIN MENU ==========" << endl;
            cout << "1. Start Campaign (Levels 1-10)" << endl;
            cout << "0. Exit" << endl;
            cout << "===============================" << endl;
            cout << "> "; int c; cin >> c;
            if(c==1) playCampaign();
            else if(c==0) { cout << "Goodbye!\n"; running=false; }
            else cout << "Invalid!\n";
        }
    }

    void playCampaign() {
        cout << "\n--- Campaign Setup ---" << endl;
        int w, h, startLvl;
        cout << "Map Width (10-40): "; cin >> w;
        cout << "Map Height (10-40): "; cin >> h;
        cout << "Starting Level (1-10): "; cin >> startLvl;
        if(w<10||w>40||h<10||h>40) { cout<<"[Error] Invalid map size!"<<endl; pause(); return; }
        if(startLvl<1||startLvl>10) { cout<<"[Error] Level must be 1-10!"<<endl; pause(); return; }

        state.currentLevel = startLvl;
        state.playerCapacity = 50; 

        while(state.currentLevel <= 10) {
            state.inventory.clear();
            state.itemsCollected = 0;
            state.hintPenalty = 0;
            state.fractionalAmounts.clear();
            clearOldPath();
            for(auto& it:state.availableLoot) it.collected = false;

            cout << "\n========================================\n";
            cout << "          STARTING LEVEL " << state.currentLevel << "\n";
            cout << "========================================\n";
            DivideConquer::generateMap(state, w, h);
            assignLoot(state);
            Printer::printMap(state.dungeonMap);
            pause();

            bool completed = handlePlay();
            if(!completed) { cout << "\n[Info] Campaign paused.\n"; return; }

            if(state.currentLevel < 10) {
                cout << "\n[SUCCESS] Level " << state.currentLevel << " Complete!";
                cout << "\n[Info] Preparing Level " << (state.currentLevel + 1) << "...\n";
                pause();
                state.currentLevel++;
            } else {
                cout << "\n🎉 CONGRATULATIONS! You conquered all 10 levels! 🎉\n";
                cout << "Final Profit: " << Hashing::getTotalValue(state) << " gold\n";
                pause();
                break;
            }
        }
    }

    bool handlePlay() {
        if(state.dungeonMap.empty()){cout<<"[Error] Generate first!"<<endl; pause(); return false;}
        cout << "\n--- Play Level ---" << endl;
        cout << "[INFO] Collect loot (1-9, A-Z), reach 'E' with target profit!" << endl;
        cout << "[INFO] Red '!' shows hint path. Step on it to clear." << endl;
        pause();

        int x=state.playerX, y=state.playerY;
        char move;

        while(true) {
            clearScreen();
            displayStatus();

            // ✅ RENDER MAP WITH COLOR CODES
            for(int i=0; i<state.dungeonMap.size(); i++){
                for(int j=0; j<state.dungeonMap[0].size(); j++) {
                    char c = state.dungeonMap[i][j];
                    if(i==x && j==y) cout << "\033[32mP\033[0m";       // Green Player
                    else if(c == '!') cout << "\033[31m!\033[0m";     // Red Hint Path
                    else cout << c;
                }
                cout << endl;
            }

            int currentProfit = Hashing::getTotalValue(state);
            if(x == state.endX && y == state.endY) {
                clearOldPath();
                if(currentProfit >= state.targetProfit) {
                    cout << "\n[SUCCESS] LEVEL COMPLETE! Profit: " << currentProfit << "/" << state.targetProfit << endl;
                    pause(); return true; 
                } else {
                    cout << "\n[Warning] Exit reached but target not met! Need " << (state.targetProfit - currentProfit) << " more gold." << endl;
                    pause();
                }
            }

            if(Hashing::getTotalWeight(state) > state.playerCapacity) {
                cout << "\n[Warning] OVERLOADED! Use H to sacrifice items." << endl;
                pause();
            }

            cout << "\nMove (WASD, I=Inventory, H=Hints, Q=Quit): ";
            cin >> move;
            int nx = x, ny = y;
            bool actionTaken = false;

            if(move=='w'||move=='W') { nx--; actionTaken=true; }
            else if(move=='s'||move=='S') { nx++; actionTaken=true; }
            else if(move=='a'||move=='A') { ny--; actionTaken=true; }
            else if(move=='d'||move=='D') { ny++; actionTaken=true; }
            else if(move=='i'||move=='I') { 
                Hashing::printInventory(state); 
                cout << endl; pause(); continue; 
            }
            else if(move=='h'||move=='H') {
                if(currentProfit < 5) {
                    cout << "\n[Error] Not enough gold for hints! (Need 5)" << endl;
                    pause();
                } else {
                    // ✅ Only deduct penalty if hint was actually used
                    if(handleHints()) state.hintPenalty += 5;
                    pause();
                }
                continue;
            }
            else if(move=='q'||move=='Q') { clearOldPath(); cout << "\n[Info] Quitting level..." << endl; return false; }
            else { cout << "\n[Error] Invalid command." << endl; pause(); continue; }

            if(actionTaken) {
                if(nx>=0 && nx<state.dungeonMap.size() && ny>=0 && ny<state.dungeonMap[0].size()) {
                    char cell = state.dungeonMap[nx][ny];
                    if(cell != '#') {
                        x = nx; y = ny;
                        state.playerX = x; state.playerY = y;

                        // ✅ CLEAR RED PATH WHEN STEPPED ON (revert to space)
                        if(cell == '!') {
                            state.dungeonMap[x][y] = ' ';
                            state.activeHintPath.erase(
                                remove(state.activeHintPath.begin(), state.activeHintPath.end(), make_pair(x,y)),
                                state.activeHintPath.end()
                            );
                        }

                        // ✅ LOOT COLLECTION
                        // Check for loot markers OR floor tiles to allow movement logic
                        if((cell>='1'&&cell<='9')||(cell>='A'&&cell<='Z') || cell==' ' || cell=='.') {
                            bool found = false;
                            for(auto& item : state.availableLoot) {
                                if(item.roomX==x && item.roomY==y && !item.collected) {
                                    found = true;
                                    int currentW = Hashing::getTotalWeight(state);
                                    bool isFractional = hasSpecialItem() && state.fractionalAmounts.count(item.id);
                                    
                                    if(isFractional) {
                                        double take = state.fractionalAmounts[item.id];
                                        if(currentW + take <= state.playerCapacity) {
                                            double ratio = take / item.weight;
                                            Item collectedPart = item;
                                            collectedPart.weight = (int)take;
                                            collectedPart.value = (int)(item.value * ratio);
                                            collectedPart.type = item.type; 
                                            state.inventory[item.id + "_frac"] = collectedPart;
                                            item.weight -= (int)take; item.value -= collectedPart.value;
                                            if(item.weight <= 0) { 
                                                item.collected = true; 
                                                if(state.dungeonMap[x][y]!='E' && state.dungeonMap[x][y]!='S') 
                                                    state.dungeonMap[x][y] = ' '; 
                                            }
                                        }
                                    } 
                                    else if(currentW + item.weight <= state.playerCapacity) {
                                        state.inventory[item.id] = item;
                                        linearProbe(hash_table, item.value);
                                        item.collected = true;
                                        if(state.dungeonMap[x][y]!='E' && state.dungeonMap[x][y]!='S') 
                                            state.dungeonMap[x][y] = ' ';
                                    }
                                    break;
                                }
                            }
                            // Clear stale markers to space
                            if(!found && state.dungeonMap[x][y]!='E' && state.dungeonMap[x][y]!='S') 
                                state.dungeonMap[x][y] = ' ';
                        }
                    } else { cout << "\n[Error] Can't move into wall!" << endl; pause(); }
                } else { cout << "\n[Error] Out of bounds!" << endl; pause(); }
            }
        }
    }

    // ✅ RETURNS TRUE ONLY IF HINT WAS ACTIVELY USED (for penalty logic)
    bool handleHints() {
        cout << "\n========== HINT SYSTEM (-5 Gold) ==========" << endl;
        bool fractional = hasSpecialItem();
        cout << (fractional ? "[MODE] Fractional Greedy (Special Item Active)" : "[MODE] 0/1 Knapsack (Standard)") << endl;
        cout << "1. Path to Exit (Backtracking)" << endl;
        cout << "2. Best Next Item (Auto: DP or Fractional Greedy)" << endl;
        cout << "0. Back" << endl;
        cout << "> "; int c; cin >> c;
        if(c==0) return false; // ✅ No penalty if backing out
        
        clearOldPath(); // Clear old path before generating new
        
        if(c==1){
            auto res = Backtracking::solveMaze(state);
            cout << "[Path to Exit] Steps: " << res.path.size() << endl;
            for(size_t i=0; i<res.path.size(); i++){
                int r=res.path[i].first, col=res.path[i].second;
                char cell=state.dungeonMap[r][col];
                cout << "(" << r << "," << col << ")";
                if((cell>='1'&&cell<='9')||(cell>='A'&&cell<='Z')) cout << "[LOOT:" << cell << "]";
                if(i < res.path.size()-1) cout << " -> ";
            } cout << endl;
            state.activeHintPath = res.path;
            
            // ✅ Only mark ' ' (floor) as '!', never overwrite loot/exit
            for(const auto& p : state.activeHintPath) {
                char& cell = state.dungeonMap[p.first][p.second];
                if(cell == ' ') {
                    cell = '!';
                }
            }
            return true;
        } 
        else if(c==2){
            // ✅ FIX 3: Find only the SINGLE best item
            cout << "\n[INFO] Finding best next item..." << endl;
            
            // Calculate based on uncollected items
            std::vector<Item> uncollected;
            for(const auto& it : state.availableLoot) if(!it.collected) uncollected.push_back(it);
            
            Result res = fractional ? Greedy::solve(state) : DynamicProgramming::solve(state);
            if(res.collectAmounts.size() > 0) state.fractionalAmounts = res.collectAmounts;
            
            if(!res.selectedItems.empty()) {
                // Get the #1 best item
                Item bestItem = res.selectedItems[0];
                
                // Find its coordinates
                for(const auto& orig : state.availableLoot) {
                    if(orig.id == bestItem.id || orig.id == bestItem.id.substr(0, bestItem.id.find("_frac"))) {
                        cout << "\n[Best Next Item] " << bestItem.name << endl;
                        cout << "  Location: (" << orig.roomX << "," << orig.roomY << ")" << endl;
                        cout << "  Weight: " << bestItem.weight << "kg | Value: " << bestItem.value << " gold" << endl;
                        
                        // ✅ Path to JUST this one item (Instant)
                        auto pathRes = Backtracking::solveTo(state, orig.roomX, orig.roomY);
                        if(pathRes.totalValue > 0) {
                            cout << "\n[Path] Steps: " << pathRes.path.size() << endl;
                            state.activeHintPath = pathRes.path;
                            
                            for(const auto& p : state.activeHintPath) {
                                char& cell = state.dungeonMap[p.first][p.second];
                                if(cell == ' ') cell = '!';
                            }
                            return true;
                        } else {
                            cout << "\n[Warning] Path blocked." << endl;
                        }
                        break;
                    }
                }
            } else {
                cout << "[Info] No items fit capacity." << endl;
            }
        }
        
        return false;
    }
};

#endif // MENU_CPP