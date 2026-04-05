#include "../Common.cpp"
#include <vector>
#include <iostream>
#include <string>

class Backtracking {
private:
    static bool solveUtil(std::vector<std::vector<char>>& maze, 
                          int x, int y, int endX, int endY,
                          std::vector<std::vector<bool>>& visited,
                          std::vector<std::pair<int,int>>& path) {
        int rows = maze.size();
        int cols = maze[0].size();
        
        if (x < 0 || x >= rows || y < 0 || y >= cols) return false;
        if (maze[x][y] == '#' || visited[x][y]) return false;
        
        path.push_back({x, y});
        
        if (x == endX && y == endY) return true;
        
        visited[x][y] = true;
        
        int dx[] = {0, 1, 0, -1};
        int dy[] = {1, 0, -1, 0};
        
        for (int i = 0; i < 4; i++) {
            if (solveUtil(maze, x + dx[i], y + dy[i], endX, endY, visited, path)) {
                return true;
            }
        }
        
        path.pop_back();
        visited[x][y] = false;
        return false;
    }
    
public:
    static Result solveMaze(GameState& state) {
        Timer timer;
        timer.startTimer();
        
        Result result;
        result.strategy = "Backtracking";
        result.totalValue = 0;
        result.memoryBytes = state.dungeonMap.size() * state.dungeonMap[0].size() * sizeof(bool);
        
        if (state.dungeonMap.size() == 0) {
            std::cout << "[Error] No map generated! Use Option 1 first." << std::endl;
            timer.stopTimer();
            result.timeMs = timer.getElapsedMs();
            return result;
        }
        
        int rows = state.dungeonMap.size();
        int cols = state.dungeonMap[0].size();
        
        int startX = 1, startY = 1;
        int endX = state.endX;
        int endY = state.endY;
        
        std::vector<std::vector<bool>> visited(rows, std::vector<bool>(cols, false));
        std::vector<std::pair<int,int>> path;
        
        bool found = solveUtil(state.dungeonMap, startX, startY, endX, endY, visited, path);
        
        timer.stopTimer();
        result.timeMs = timer.getElapsedMs();
        result.totalValue = found ? 1 : 0;
        
        if (found) {
            std::cout << "\n[OK] Path Found!" << std::endl;
            std::cout << "[Stats] Total Steps: " << path.size() << std::endl;
            
            // Print full path in clean format
            std::cout << "\n[Path Coordinates]:" << std::endl;
            std::cout << "Start: (" << path[0].first << ", " << path[0].second << ")" << std::endl;
            
            // Show path in chunks of 10 for readability
            int chunkSize = 10;
            int totalChunks = (path.size() + chunkSize - 1) / chunkSize;
            
            for (int chunk = 0; chunk < totalChunks; chunk++) {
                int start = chunk * chunkSize;
                int end = std::min((int)path.size(), start + chunkSize);
                
                std::cout << "  ";
                for (int i = start; i < end; i++) {
                    std::cout << "(" << path[i].first << "," << path[i].second << ")";
                    if (i < end - 1) std::cout << " -> ";
                }
                std::cout << std::endl;
            }
            
            std::cout << "End: (" << path.back().first << ", " << path.back().second << ")" << std::endl;
            
        } else {
            std::cout << "\n[Error] No Path Found!" << std::endl;
        }
        
        return result;
    }
};