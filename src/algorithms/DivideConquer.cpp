#ifndef DIVIDE_CONQUER_CPP
#define DIVIDE_CONQUER_CPP

#include "../Common.cpp"
#include <cstdlib>
#include <ctime>
#include <iostream>
#include <vector>

using namespace std;

struct Room {
    int x, y, w, h;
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
                if (c != endC) { c += (c < endC) ? 1 : -1; moved = true; }
            } else {
                if (r != endR) { r += (r < endR) ? 1 : -1; moved = true; }
            }
            if (!moved) {
                if (r != endR) r += (r < endR) ? 1 : -1;
                else if (c != endC) c += (c < endC) ? 1 : -1;
            }
            if (r >= 0 && r < rows && c >= 0 && c < cols) map[r][c] = ' ';
        }
    }

    static void connectRooms(vector<vector<char>> &map, const Room &r1, const Room &r2) {
        carveZigZag(map, r1.x + r1.h/2, r1.y + r1.w/2, r2.x + r2.h/2, r2.y + r2.w/2);
    }

public:
    static void generateMap(GameState &state, int width, int height) {
        // ✅ FIXED SEEDS PER LEVEL (deterministic & reproducible)
        int levelSeeds[] = {0, 1042, 2084, 3126, 4168, 5210, 6252, 7294, 8336, 9378, 10420};
        srand(levelSeeds[state.currentLevel]);

        vector<Room> rooms;
        partition(rooms, 0, 0, width, height, 0);
        state.dungeonMap.assign(height, vector<char>(width, '#'));
        for (const auto &room : rooms) {
            for (int r = room.x + 1; r < room.x + room.h - 1; r++)
                for (int c = room.y + 1; c < room.y + room.w - 1; c++)
                    if (r >= 0 && r < height && c >= 0 && c < width)
                        state.dungeonMap[r][c] = ' ';
        }
        for (size_t i = 0; i + 1 < rooms.size(); i++)
            connectRooms(state.dungeonMap, rooms[i], rooms[i + 1]);
        carveZigZag(state.dungeonMap, 1, 1, height - 2, width - 2);
        
        state.playerX = 1; state.playerY = 1;
        state.endX = height - 2; state.endY = width - 2;
        state.dungeonMap[1][1] = 'S';
        state.dungeonMap[state.endX][state.endY] = 'E';
        
        cout << "\n[OK] Level " << state.currentLevel << " Generated" << endl;
        cout << "[OK] Rooms: " << rooms.size() << " | Size: " << height << "x" << width << endl;
    }
};

#endif // DIVIDE_CONQUER_CPP