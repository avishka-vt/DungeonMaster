#include <cstdlib> // for rand()
#include <ctime>   // for time()
#include <iostream>
#include <vector>

using namespace std;

void assignLoot(GameState &state) {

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
    }

    Item item = state.availableLoot[k];

    cout << "Room (" << x << "," << y << ") -> " << item.name
         << " [W:" << item.weight << ", V:" << item.value << "]" << endl;

    //  Mark with '*'
    state.dungeonMap[x][y] = '.';
  }

  cout << "\n[INFO] '.' marks rooms with treasure\n";
}
