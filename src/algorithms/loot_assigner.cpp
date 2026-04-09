#include "../Common.cpp"
#include <cstdlib>
#include <ctime>
#include <iostream>
#include <vector>

using namespace std;

void assignLoot(GameState &state) {
    int rows = state.dungeonMap.size();
    int cols = state.dungeonMap[0].size();

<<<<<<< HEAD
    // Seed random only once
    static bool seeded = false;
    if (!seeded) {
        srand(time(0));
        seeded = true;
=======
  int rows = state.dungeonMap.size();
  int cols = state.dungeonMap[0].size();

  //  Seed random (IMPORTANT → only once ideally in main, but ok here)
  srand(time(0));

  //cout << "\n[DEBUG] Random loot assignment using rand():\n";

  //  Loop through all items
  for (int k = 0; k < state.availableLoot.size(); k++) {

    int x, y;

    //  Keep picking random position until it's empty
    while (true) {
      x = rand() % rows;
      y = rand() % cols;

      if (state.dungeonMap[x][y] == ' ') {
        break;
      }
>>>>>>> fd88dc4e58b6368fae7e70f5c8213823882d1c58
    }

    cout << "\n[INFO] Assigning random loot to rooms..." << endl;

    int totalLootValue = 0;
    int totalLootWeight = 0;

    // Loop through all items
    for (int k = 0; k < state.availableLoot.size(); k++) {
        int x, y;
        int attempts = 0;
        const int maxAttempts = 1000;

        // Keep picking random position until it's a floor tile
        while (attempts < maxAttempts) {
            x = rand() % rows;
            y = rand() % cols;

            // Check if position is valid (floor, not start, not end)
            if (state.dungeonMap[x][y] == '.' || state.dungeonMap[x][y] == ' ') {
                if (!((x == 1 && y == 1) || (x == state.endX && y == state.endY))) {
                    break;
                }
            }
            attempts++;
        }

        if (attempts >= maxAttempts) {
            cout << "[Warning] Could not place item: " << state.availableLoot[k].name << endl;
            continue;
        }

        // Update the item with its position (vector-based, no hashing)
        state.availableLoot[k].roomX = x;
        state.availableLoot[k].roomY = y;
        state.availableLoot[k].collected = false;
        
        // Mark on map with special character (1-9 for visibility)
        char lootMarker = '1' + (k % 9);
        state.dungeonMap[x][y] = lootMarker;

        totalLootValue += state.availableLoot[k].value;
        totalLootWeight += state.availableLoot[k].weight;

        cout << "  Room (" << x << "," << y << ") -> " << state.availableLoot[k].name 
             << " [W:" << state.availableLoot[k].weight << ", V:" << state.availableLoot[k].value << "]" << endl;
    }

    // CRITICAL: Ensure total loot weight > player capacity
    if (totalLootWeight <= state.playerCapacity) {
        cout << "\n[INFO] Adjusting loot to ensure capacity constraint..." << endl;
        int extraWeightNeeded = state.playerCapacity - totalLootWeight + 10;
        
        // Add dummy heavy items
        for (int i = 0; i < extraWeightNeeded / 5; i++) {
            Item heavyItem;
            heavyItem.id = "HEAVY_" + to_string(i);
            heavyItem.name = "Heavy Chest " + to_string(i+1);
            heavyItem.weight = 5;
            heavyItem.value = 10;
            heavyItem.type = "Junk";
            heavyItem.collected = false;
            
            int x = rand() % (rows - 2) + 1;
            int y = rand() % (cols - 2) + 1;
            
            if (state.dungeonMap[x][y] == '.' || state.dungeonMap[x][y] == ' ') {
                heavyItem.roomX = x;
                heavyItem.roomY = y;
                state.availableLoot.push_back(heavyItem);
                state.dungeonMap[x][y] = 'H';
                totalLootWeight += 5;
            }
        }
    }

    // Set target profit (70% of total loot value)
    state.targetProfit = static_cast<int>(totalLootValue * 0.7);
    
    cout << "\n[INFO] Total Loot Value: " << totalLootValue << " gold" << endl;
    cout << "[INFO] Total Loot Weight: " << totalLootWeight << " kg" << endl;
    cout << "[INFO] Player Capacity: " << state.playerCapacity << " kg" << endl;
    cout << "[INFO] Target Profit: " << state.targetProfit << " gold" << endl;
    cout << "[WARNING] Cannot collect all items - choose wisely!" << endl;
    cout << "\n[INFO] Map markers: '1'-'9' = loot, 'H' = heavy item" << endl;
}