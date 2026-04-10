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
    int x, y, w, h;  // x=row_start, y=col_start, w=height, h=width
};

class DivideConquer {
private:
    static void partition(vector<Room> &rooms, int x, int y, int w, int h, int depth) {
        if (w <= 3 || h <= 3 || depth >= 6) {
            if (w > 2 && h > 2) rooms.push_back({x, y, w, h});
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
            if (w > 2 && h > 2) rooms.push_back({x, y, w, h});
        }
    }

    static void carveZigZag(vector<vector<char>> &map, int r, int c, int endR, int endC) {
        int rows = map.size(), cols = map[0].size();
        
        while (r != endR || c != endC) {
            bool moved = false;
            if (rand() % 2 == 0) {
                if (c != endC) { 
                    c += (c < endC) ? 1 : -1; 
                    moved = true; 
                }
            } else {
                if (r != endR) { 
                    r += (r < endR) ? 1 : -1; 
                    moved = true; 
                }
            }
            
            // If preferred direction was already aligned, force the other
            if (!moved) {
                if (r != endR) r += (r < endR) ? 1 : -1;
                else if (c != endC) c += (c < endC) ? 1 : -1;
            }

            // Bounds check & carve path
            if (r >= 0 && r < rows && c >= 0 && c < cols) {
                map[r][c] = ' ';
            }
        }
    }

    static void connectRooms(vector<vector<char>> &map, const Room &r1, const Room &r2) {
        int r1c = r1.x + r1.h / 2;
        int c1 = r1.y + r1.w / 2;
        int r2c = r2.x + r2.h / 2;
        int c2 = r2.y + r2.w / 2;
        
        carveZigZag(map, r1c, c1, r2c, c2);
    }

    static void ensurePath(vector<vector<char>> &map, int startX, int startY, int endX, int endY) {
        carveZigZag(map, startX, startY, endX, endY);
    }

public:
    static void generateMap(GameState &state, int width, int height) {
        static bool seeded = false;
        if (!seeded) { srand(time(0)); seeded = true; }

        vector<Room> rooms;
        partition(rooms, 0, 0, width, height, 0);

        state.dungeonMap.assign(height, vector<char>(width, '#'));

        // Carve rooms
        for (const auto &room : rooms) {
            for (int r = room.x + 1; r < room.x + room.h - 1; r++) {
                for (int c = room.y + 1; c < room.y + room.w - 1; c++) {
                    if (r >= 0 && r < height && c >= 0 && c < width) {
                        state.dungeonMap[r][c] = ' ';
                    }
                }
            }
        }

        // Connect adjacent rooms with zig-zag corridors
        for (size_t i = 0; i + 1 < rooms.size(); i++) {
            connectRooms(state.dungeonMap, rooms[i], rooms[i + 1]);
        }

        //Guarantee path from Start to Exit
        ensurePath(state.dungeonMap, 1, 1, height - 2, width - 2);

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
        cout << "[Info] Zig-zag corridors guarantee full connectivity" << endl;
    }
};