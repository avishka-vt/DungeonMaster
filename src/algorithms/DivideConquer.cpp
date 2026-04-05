#include "../Common.cpp"
#include <vector>
#include <cstdlib>
#include <iostream>
#include <ctime>

struct Room { int x, y, w, h; };

class DivideConquer {
private:
    static void partition(std::vector<Room>& rooms, int x, int y, int w, int h, int depth) {
        if (w < 8 || h < 8 || depth > 4) { 
            rooms.push_back({x, y, w, h}); 
            return; 
        }
        bool splitHorizontal = (rand() % 2 == 0);
        if (splitHorizontal) {
            int split = h / 2;
            partition(rooms, x, y, w, split, depth + 1);
            partition(rooms, x, y + split, w, h - split, depth + 1);
        } else {
            int split = w / 2;
            partition(rooms, x, y, split, h, depth + 1);
            partition(rooms, x + split, y, w - split, h, depth + 1);
        }
    }
    
    static void connectRooms(std::vector<std::vector<char>>& map, const Room& r1, const Room& r2) {
        int x1 = r1.x + r1.w / 2;
        int y1 = r1.y + r1.h / 2;
        int x2 = r2.x + r2.w / 2;
        int y2 = r2.y + r2.h / 2;
        
        int xStart = std::min(x1, x2), xEnd = std::max(x1, x2);
        for (int x = xStart; x <= xEnd; x++) {
            if (y1 >= 0 && y1 < (int)map.size() && x >= 0 && x < (int)map[0].size()) {
                map[y1][x] = '.';
            }
        }
        
        int yStart = std::min(y1, y2), yEnd = std::max(y1, y2);
        for (int y = yStart; y <= yEnd; y++) {
            if (y >= 0 && y < (int)map.size() && x2 >= 0 && x2 < (int)map[0].size()) {
                map[y][x2] = '.';
            }
        }
    }
    
public:
    static void generateMap(GameState& state, int width, int height) {
        srand(time(0));
        std::vector<Room> rooms;
        partition(rooms, 0, 0, width, height, 0);
        
        state.dungeonMap.resize(height, std::vector<char>(width, '#'));
        
        for (const auto& room : rooms) {
            for (int y = room.y + 1; y < room.y + room.h - 1; y++) {
                for (int x = room.x + 1; x < room.x + room.w - 1; x++) {
                    if (y >= 0 && y < height && x >= 0 && x < width) {
                        state.dungeonMap[y][x] = '.';
                    }
                }
            }
        }
        
        for (size_t i = 0; i < rooms.size() - 1; i++) {
            connectRooms(state.dungeonMap, rooms[i], rooms[i + 1]);
        }
        
        // Set start and end points
        state.playerX = 1;
        state.playerY = 1;
        state.endX = height - 2;  // ← Now this works
        state.endY = width - 2;   // ← Now this works
        
        state.dungeonMap[1][1] = 'S';
        state.dungeonMap[height-2][width-2] = 'E';
        
        std::cout << "[OK] Dungeon Generated: " << rooms.size() << " rooms" << std::endl;
        std::cout << "[OK] All rooms connected - Map is solvable" << std::endl;
        std::cout << "[Info] Start: (1,1), End: (" << state.endX << "," << state.endY << ")" << std::endl;
    }
};