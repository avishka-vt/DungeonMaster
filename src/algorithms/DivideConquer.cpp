#include "../Common.cpp"
#include <vector>
#include <cstdlib>
#include <iostream>
#include <ctime>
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
    static void partition(vector<Room>& rooms, int x, int y, int w, int h, int depth) {
        // Base case: stop if region is too small or max recursion depth reached
        if (w <= 4 || h <= 4 || depth >= 5) {
            if (w > 2 && h > 2) {  // Only store if large enough for 1-cell interior
                rooms.push_back({x, y, w, h});
            }
            return;
        }
        
        bool splitHorizontal = (rand() % 2 == 0);
        
        // Horizontal split = divide HEIGHT (rows)
        if (splitHorizontal && h > 6) {
            // split ensures both children have min size 3: range [3, h-3]
            int split = 3 + (rand() % (h - 5));
            // Top partition
            partition(rooms, x, y, w, split, depth + 1);
            // Bottom partition
            partition(rooms, x + split, y, w, h - split, depth + 1);
        } 
        // Vertical split = divide WIDTH (columns)
        else if (w > 6) {
            int split = 3 + (rand() % (w - 5));
            // Left partition
            partition(rooms, x, y, split, h, depth + 1);
            // Right partition
            partition(rooms, x, y + split, w - split, h, depth + 1);
        } 
        // Cannot split further -> store as final room
        else {
            if (w > 2 && h > 2) {
                rooms.push_back({x, y, w, h});
            }
        }
    }
    
    static void connectRooms(vector<vector<char>>& map, const Room& r1, const Room& r2) {
        // Calculate centers using convention: row = x + h/2, col = y + w/2
        int row1 = r1.x + r1.h / 2;
        int col1 = r1.y + r1.w / 2;
        int row2 = r2.x + r2.h / 2;
        int col2 = r2.y + r2.w / 2;
        
        int rows = map.size();    // Total height
        int cols = map[0].size(); // Total width
        
        // 1. Horizontal corridor (constant row, vary column)
        int colStart = min(col1, col2), colEnd = max(col1, col2);
        for (int c = colStart; c <= colEnd; c++) {
            if (row1 >= 0 && row1 < rows && c >= 0 && c < cols) {
                map[row1][c] = '.';
            }
        }
        
        // 2. Vertical corridor (constant column, vary row)
        int rowStart = min(row1, row2), rowEnd = max(row1, row2);
        for (int r = rowStart; r <= rowEnd; r++) {
            if (r >= 0 && r < rows && col2 >= 0 && col2 < cols) {
                map[r][col2] = '.';
            }
        }
    }
    
public:
    static void generateMap(GameState& state, int width, int height) {
        srand(time(0));
        vector<Room> rooms;
        
        // Start partitioning: x=0, y=0, w=width, h=height
        partition(rooms, 0, 0, width, height, 0);
        
        // Initialize map: [row][col] → height rows, width columns
        state.dungeonMap.resize(height, vector<char>(width, '#'));
        
        // Carve out room interiors (preserve 1-cell border)
        for (const auto& room : rooms) {
            // Row range: [room.x + 1, room.x + room.h - 1)
            for (int r = room.x + 1; r < room.x + room.h - 1; r++) {
                // Col range: [room.y + 1, room.y + room.w - 1)
                for (int c = room.y + 1; c < room.y + room.w - 1; c++) {
                    if (r >= 0 && r < height && c >= 0 && c < width) {
                        state.dungeonMap[r][c] = '.';
                    }
                }
            }
        }
        
        // Connect adjacent rooms sequentially
        for (size_t i = 0; i + 1 < rooms.size(); i++) {
            connectRooms(state.dungeonMap, rooms[i], rooms[i + 1]);
        }
        
        // Set start/end positions
        state.playerX = 1;              // Row 1
        state.playerY = 1;              // Col 1
        state.endX = height - 2;        // Row near bottom
        state.endY = width - 2;         // Col near right
        
        // Mark start/end with bounds validation
        if (1 < height && 1 < width) {
            state.dungeonMap[1][1] = 'S';
        }
        if (state.endX >= 0 && state.endX < height && state.endY >= 0 && state.endY < width) {
            state.dungeonMap[state.endX][state.endY] = 'E';
        }
        
        cout << "[OK] Dungeon Generated: " << rooms.size() << " rooms" << endl;
        cout << "[OK] Map Size: " << height << "x" << width << " (rows x cols)" << endl;
        cout << "[Info] Start: (" << state.playerX << "," << state.playerY << "), End: (" << state.endX << "," << state.endY << ")" << endl;
    }
};