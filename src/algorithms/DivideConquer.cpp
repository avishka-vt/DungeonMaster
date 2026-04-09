#include "../Common.cpp"
#include <cstdlib>
#include <ctime>
#include <iostream>
#include <vector>

using namespace std;

// cordinates
// X : Start Row Index    (Vertical axis, 0 at top)
// Y : Start Column Index (Horizontal axis, 0 at left)
// W : Width              (Number of columns, horizontal extent)
// H : Height             (Number of rows, vertical extent)
// 
// Map Access   : state.dungeonMap[ROW][COL]  →  state.dungeonMap[x][y]
// Row Bounds   : [X, X + H)
// Col Bounds   : [Y, Y + W)
// Interior     : [X+1, X+H-1) × [Y+1, Y+W-1)

struct Room {
  int x, y, w, h;
};

class DivideConquer {
private:
  static void partition(vector<Room> &rooms, int x, int y, int w, int h,
                        int depth) {

    
    if (w <= 3 || h <= 3 || depth >= 6) {
      if (w > 2 && h > 2) {
        rooms.push_back({x, y, w, h});
      }
      return;
    }

    bool splitHorizontal = (rand() % 2 == 0);

    if (splitHorizontal && h > 6) {
      int split = 3 + (rand() % (h - 5));
      partition(rooms, x, y, w, split, depth + 1);
      partition(rooms, x + split, y, w, h - split, depth + 1);
    } else if (w > 6) {
      int split = 3 + (rand() % (w - 5));
      partition(rooms, x, y, split, h, depth + 1);
      partition(rooms, x, y + split, w - split, h, depth + 1);
    } else {
      if (w > 2 && h > 2) {
        rooms.push_back({x, y, w, h});
      }
    }
  }

  //  ZIG-ZAG CORRIDOR
  static void connectRooms(vector<vector<char>> &map, const Room &r1,
                           const Room &r2) {
    int row1 = r1.x + r1.h / 2;
    int col1 = r1.y + r1.w / 2;
    int row2 = r2.x + r2.h / 2;
    int col2 = r2.y + r2.w / 2;

    int r = row1, c = col1;

    while (r != row2 || c != col2) {
      if (rand() % 2) {
        if (r < row2)
          r++;
        else if (r > row2)
          r--;
      } else {
        if (c < col2)
          c++;
        else if (c > col2)
          c--;
      }

      if (r >= 0 && r < map.size() && c >= 0 && c < map[0].size()) {
        map[r][c] = ' ';
      }
    }
  }

public:
  static void ensurePath(vector<vector<char>> &map, int startX, int startY,
                         int endX, int endY, vector<vector<bool>> &safePath) {
    int x = startX, y = startY;

    while (x != endX || y != endY) {
      map[x][y] = ' ';
      safePath[x][y] = true;

      if (rand() % 2) {
        if (x < endX)
          x++;
        else if (x > endX)
          x--;
      } else {
        if (y < endY)
          y++;
        else if (y > endY)
          y--;
      }
    }

    map[endX][endY] = ' ';
    safePath[endX][endY] = true;
  }
  static void generateMap(GameState &state, int width, int height) {

    //  Seed only once (optional improvement)
    static bool seeded = false;
    if (!seeded) {
      srand(time(0));
      seeded = true;
    }

    vector<Room> rooms;

    partition(rooms, 0, 0, width, height, 0);

    state.dungeonMap.assign(height, vector<char>(width, '#'));
    vector<vector<bool>> safePath(height, vector<bool>(width, false));

    //  Carve rooms
    for (const auto &room : rooms) {
      for (int r = room.x + 1; r < room.x + room.h - 1; r++) {
        for (int c = room.y + 1; c < room.y + room.w - 1; c++) {
          if (r >= 0 && r < height && c >= 0 && c < width) {
            state.dungeonMap[r][c] = ' ';
          }
        }
      }
    }

    //  Connect rooms
    for (size_t i = 0; i + 1 < rooms.size(); i++) {
      connectRooms(state.dungeonMap, rooms[i], rooms[i + 1]);
    }
    //  Ensure guaranteed path
    ensurePath(state.dungeonMap, 1, 1, height - 2, width - 2, safePath);

    //  ADD RANDOM OBSTACLES (makes maze harder)
    for (int i = 1; i < height - 1; i++) {
      for (int j = 1; j < width - 1; j++) {

        //  Don't block guaranteed path
        if (safePath[i][j])
          continue;

        //  Don't block start/end
        if ((i == 1 && j == 1) || (i == height - 2 && j == width - 2))
          continue;

        if (state.dungeonMap[i][j] == ' ' && rand() % 5 == 0) {
          state.dungeonMap[i][j] = '#';
        }
      }
    }

    //  Set start and end
    state.playerX = 1;
    state.playerY = 1;
    state.endX = height - 2;
    state.endY = width - 2;

    state.dungeonMap[1][1] = 'S';
    state.dungeonMap[state.endX][state.endY] = 'E';

    cout << "[OK] Dungeon Generated: " << rooms.size() << " rooms" << endl;
    cout << "[OK] Map Size: " << height << "x" << width << endl;
    cout << "[Info] Start: (" << state.playerX << "," << state.playerY
         << "), End: (" << state.endX << "," << state.endY << ")" << endl;
  }
};
