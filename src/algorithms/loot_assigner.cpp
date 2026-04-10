#include "../Common.cpp"
#include <cstdlib>
#include <ctime>
#include <iostream>
#include <vector>

using namespace std;

void assignLoot(GameState &state) {
    int rows = state.dungeonMap.size();
    int cols = state.dungeonMap[0].size();

    static bool seeded = false;
    if (!seeded) { srand(time(0)); seeded = true; }

    cout << "\n[INFO] Assigning random loot to rooms..." << endl;

    int totalLootValue = 0;
    int totalLootWeight = 0;
    int placedCount = 0;

    for (int k = 0; k < state.availableLoot.size(); k++) {
        int x, y;
        int attempts = 0;
        const int maxAttempts = 2000;

        while (attempts < maxAttempts) {
            x = 1 + rand() % (rows - 2);
            y = 1 + rand() % (cols - 2);

            if ((state.dungeonMap[x][y] == '.' || state.dungeonMap[x][y] == ' ') &&
                !((x == 1 && y == 1) || (x == state.endX && y == state.endY))) {
                break;
            }
            attempts++;
        }

        if (attempts >= maxAttempts) {
            cout << "[Warning] Could not place item: " << state.availableLoot[k].name << endl;
            continue;
        }

        state.availableLoot[k].roomX = x;
        state.availableLoot[k].roomY = y;
        state.availableLoot[k].collected = false;

        char lootMarker;
        if (k < 9) lootMarker = '1' + k;
        else lootMarker = 'A' + (k - 9);

        state.dungeonMap[x][y] = lootMarker;
        placedCount++;

        totalLootValue += state.availableLoot[k].value;
        totalLootWeight += state.availableLoot[k].weight;

        cout << "  [" << lootMarker << "] Room (" << x << "," << y << ") -> "
             << state.availableLoot[k].name
             << " [W:" << state.availableLoot[k].weight << ", V:" << state.availableLoot[k].value << "]" << endl;
    }

    if (totalLootWeight <= state.playerCapacity && placedCount > 0) {
        cout << "\n[INFO] Adjusting loot to ensure capacity constraint..." << endl;
        int extraWeightNeeded = state.playerCapacity - totalLootWeight + 10;

        for (int i = 0; i < extraWeightNeeded / 5; i++) {
            Item heavyItem;
            heavyItem.id = "HEAVY_" + to_string(i);
            heavyItem.name = "Heavy Chest " + to_string(i + 1);
            heavyItem.weight = 5;
            heavyItem.value = 10;
            heavyItem.type = "Junk";
            heavyItem.collected = false;

            int x = 1 + rand() % (rows - 2);
            int y = 1 + rand() % (cols - 2);

            if ((state.dungeonMap[x][y] == '.' || state.dungeonMap[x][y] == ' ') &&
                !((x == 1 && y == 1) || (x == state.endX && y == state.endY))) {

                heavyItem.roomX = x;
                heavyItem.roomY = y;

                int itemIndex = state.availableLoot.size();
                char lootMarker = (itemIndex < 9) ? ('1' + itemIndex) : ('A' + (itemIndex - 9));

                state.availableLoot.push_back(heavyItem);
                state.dungeonMap[x][y] = lootMarker;
                totalLootWeight += 5;
                placedCount++;

                cout << "  [" << lootMarker << "] Room (" << x << "," << y << ") -> "
                     << heavyItem.name << " [HEAVY]" << endl;
            }
        }
    }

    state.targetProfit = static_cast<int>(totalLootValue * 0.5);

    cout << "\n[INFO] Placed " << placedCount << " items" << endl;
    cout << "[INFO] Total Loot Value: " << totalLootValue << " gold" << endl;
    cout << "[INFO] Total Loot Weight: " << totalLootWeight << " kg" << endl;
    cout << "[INFO] Player Capacity: " << state.playerCapacity << " kg" << endl;
    cout << "[INFO] Target Profit: " << state.targetProfit << " gold" << endl;
    cout << "[WARNING] Cannot collect all items - choose wisely!" << endl;
    cout << "\n[INFO] Markers: '1'-'9' = items 1-9, 'A'-'Z' = items 10+" << endl;
}