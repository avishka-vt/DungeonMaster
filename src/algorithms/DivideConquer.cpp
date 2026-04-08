#include "../Common.cpp"
#include <vector>
#include <cstdlib>
#include <iostream>
#include <ctime>

// Room: x=row_start, y=col_start, w=row_height, h=col_width
struct Room { 
    int x, y, w, h;
};

class DivideConquer {
private:
    static void partition(std::vector<Room>& rooms, int x, int y, int w, int h, int depth) {
        // w = height (rows), h = width (cols)
        if (w <= 4 || h <= 4 || depth >= 5) {
            if (w > 2 && h > 2) {
                rooms.push_back({x, y, w, h});
            }
            return;
        }
        
        bool splitHorizontal = (rand() % 2 == 0);
        
        if (splitHorizontal && w > 6) {
            // Split along rows (x-axis, vertical)
            int split = 3 + (rand() % (w - 5));
            partition(rooms, x, y, split, h, depth + 1);
            partition(rooms, x + split, y, w - split, h, depth + 1);
        } 
        else if (h > 6) {
            // Split along columns (y-axis, horizontal)
            int split = 3 + (rand() % (h - 5));
            partition(rooms, x, y, w, split, depth + 1);
            partition(rooms, x, y + split, w, h - split, depth + 1);
        } 
        else {
            rooms.push_back({x, y, w, h});
        }
    }
    
    static void connectRooms(std::vector<std::vector<char>>& map, const Room& r1, const Room& r2) {
        // Center of each room: x=row, y=col
        int x1 = r1.x + r1.w / 2;  // row center
        int y1 = r1.y + r1.h / 2;  // col center
        int x2 = r2.x + r2.w / 2;
        int y2 = r2.y + r2.h / 2;
        
        int rows = map.size();    // = height
        int cols = map[0].size(); // = width
        
        // Horizontal corridor: same row, vary column
        int yStart = std::min(y1, y2), yEnd = std::max(y1, y2);
        for (int y = yStart; y <= yEnd; y++) {
            if (x1 >= 0 && x1 < rows && y >= 0 && y < cols) {
                map[x1][y] = '.';
            }
        }
        
        // Vertical corridor: same col, vary row
        int xStart = std::min(x1, x2), xEnd = std::max(x1, x2);
        for (int x = xStart; x <= xEnd; x++) {
            if (x >= 0 && x < rows && y2 >= 0 && y2 < cols) {
                map[x][y2] = '.';
            }
        }
    }
    
public:
    static void generateMap(GameState& state, int width, int height) {
        // width = columns (y: 0 to width-1)
        // height = rows (x: 0 to height-1)
        
        srand(time(0));
        std::vector<Room> rooms;
        
        // Partition: x=0,y=0, w=height(rows), h=width(cols)
        partition(rooms, 0, 0, height, width, 0);
        
        // Map: [row][col] = [x][y], with height rows and width cols
        state.dungeonMap.resize(height, std::vector<char>(width, '#'));
        
        // Carve rooms: map[x][y] where x in [0,height), y in [0,width)
        for (const auto& room : rooms) {
            for (int x = room.x + 1; x < room.x + room.w - 1; x++) {
                for (int y = room.y + 1; y < room.y + room.h - 1; y++) {
                    if (x >= 0 && x < height && y >= 0 && y < width) {
                        state.dungeonMap[x][y] = '.';
                    }
                }
            }
        }
        
        // Connect rooms
        for (size_t i = 0; i + 1 < rooms.size(); i++) {
            connectRooms(state.dungeonMap, rooms[i], rooms[i + 1]);
        }
        
        // Start/end: x=row, y=col
        state.playerX = 1;  // row
        state.playerY = 1;  // col
        state.endX = height - 2;  // row index (height-based)
        state.endY = width - 2;   // col index (width-based)
        
        // Mark with bounds check
        if (1 < height && 1 < width) {
            state.dungeonMap[1][1] = 'S';
        }
        if (state.endX >= 0 && state.endX < height && state.endY >= 0 && state.endY < width) {
            state.dungeonMap[state.endX][state.endY] = 'E';
        }
        
        std::cout << "[OK] Dungeon Generated: " << rooms.size() << " rooms" << std::endl;
        std::cout << "[OK] Map Size: " << height << " rows x " << width << " cols" << std::endl;
        std::cout << "[Info] Start: row=" << state.playerX << ", col=" << state.playerY 
                  << ", End: row=" << state.endX << ", col=" << state.endY << std::endl;
    }
};