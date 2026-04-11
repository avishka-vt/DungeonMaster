#ifndef LOOT_ASSIGNER_CPP
#define LOOT_ASSIGNER_CPP

#include "../Common.cpp"
#include <cstdlib>
#include <iostream>
#include <vector>

using namespace std;

void assignLoot(GameState &state) {
    int rows = state.dungeonMap.size();
    int cols = state.dungeonMap[0].size();
    cout << "\n[INFO] Assigning loot..." << endl;
    int totalValue = 0, totalWeight = 0, placed = 0;
    bool specialPlaced = false;

    for (int k = 0; k < state.availableLoot.size(); k++) {
        int x, y, attempts = 0;
        while (attempts < 2000) {
            x = 1 + rand() % (rows - 2);
            y = 1 + rand() % (cols - 2);
            // ✅ CHANGED: Check for ' ' instead of '.'
            if ((state.dungeonMap[x][y] == ' ' || state.dungeonMap[x][y] == '.') &&
                !((x == 1 && y == 1) || (x == state.endX && y == state.endY))) break;
            attempts++;
        }
        if (attempts >= 2000) continue;

        state.availableLoot[k].roomX = x;
        state.availableLoot[k].roomY = y;
        state.availableLoot[k].collected = false;
        
        if (!specialPlaced) {
            state.availableLoot[k].type = "Special";
            state.availableLoot[k].name = "Special Gem";
            state.availableLoot[k].value = 100;
            state.availableLoot[k].weight = 3;
            specialPlaced = true;
        }

        char marker;
        int idx = k;
        while (true) {
            if (idx < 9) marker = '1' + idx;
            else marker = 'A' + (idx - 9);
            if (marker != 'E' && marker != 'S' && marker != 'P') break;
            idx++;
        }

        state.dungeonMap[x][y] = marker;
        placed++;
        totalValue += state.availableLoot[k].value;
        totalWeight += state.availableLoot[k].weight;
        cout << "  [" << marker << "] (" << x << "," << y << ") -> " 
             << state.availableLoot[k].name << " [W:" << state.availableLoot[k].weight 
             << ", V:" << state.availableLoot[k].value << "]" << endl;
    }

    if (totalWeight <= state.playerCapacity && placed > 0) {
        int needed = state.playerCapacity - totalWeight + 10;
        for (int i = 0; i < needed / 5; i++) {
            Item h; h.id = "H_" + to_string(i); h.name = "Heavy Chest " + to_string(i+1);
            h.weight = 5; h.value = 10; h.type = "Junk"; h.collected = false;
            int x = 1 + rand() % (rows - 2), y = 1 + rand() % (cols - 2);
            // ✅ CHANGED: Check for ' ' instead of '.'
            if ((state.dungeonMap[x][y] == ' ' || state.dungeonMap[x][y] == '.') &&
                !((x == 1 && y == 1) || (x == state.endX && y == state.endY))) {
                h.roomX = x; h.roomY = y;
                
                char m; int idxx = state.availableLoot.size();
                while (true) {
                    if (idxx < 9) m = '1' + idxx;
                    else m = 'A' + (idxx - 9);
                    if (m != 'E' && m != 'S' && m != 'P') break;
                    idxx++;
                }

                state.availableLoot.push_back(h);
                state.dungeonMap[x][y] = m;
                totalWeight += 5; placed++;
            }
        }
    }

    state.targetProfit = static_cast<int>(totalValue * 0.7);
    cout << "\n[INFO] Placed: " << placed << " | Total Value: " << totalValue 
         << " | Target: " << state.targetProfit << " | Capacity: " << state.playerCapacity << endl;
}

#endif // LOOT_ASSIGNER_CPP