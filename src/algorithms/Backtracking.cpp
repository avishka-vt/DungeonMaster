#ifndef BACKTRACKING_CPP
#define BACKTRACKING_CPP

#include "../Common.cpp"
#include <vector>
#include <iostream>

class Backtracking {
private:
    static bool solveUtil(const std::vector<std::vector<char>>& maze, int x, int y, int tx, int ty,
                          std::vector<std::vector<bool>>& vis, std::vector<std::pair<int,int>>& path) {
        int R = maze.size(), C = maze[0].size();
        if (x<0 || x>=R || y<0 || y>=C || maze[x][y]=='#' || vis[x][y]) return false;
        
        path.push_back({x, y});
        if (x==tx && y==ty) return true;
        
        vis[x][y] = true;
        int dx[] = {0, 1, 0, -1}, dy[] = {1, 0, -1, 0};
        
        for(int i=0; i<4; i++) {
            if(solveUtil(maze, x+dx[i], y+dy[i], tx, ty, vis, path)) return true;
        }
        
        path.pop_back(); 
        vis[x][y]=false; 
        return false;
    }

public:
    static Result solveMaze(const GameState& state) {
        Timer timer; timer.startTimer();
        Result res; res.strategy = "Backtracking";
        int R = state.dungeonMap.size(), C = state.dungeonMap[0].size();
        std::vector<std::vector<bool>> vis(R, std::vector<bool>(C, false));
        
        solveUtil(state.dungeonMap, state.playerX, state.playerY, state.endX, state.endY, vis, res.path);
        
        timer.stopTimer(); res.timeMs = timer.getElapsedMs();
        res.totalValue = (res.path.size() > 0) ? 1 : 0;
        return res;
    }

    static Result solveTo(const GameState& state, int tx, int ty) {
        Timer timer; timer.startTimer();
        Result res; res.strategy = "Pathfinding";
        int R = state.dungeonMap.size(), C = state.dungeonMap[0].size();
        std::vector<std::vector<bool>> vis(R, std::vector<bool>(C, false));
        
        solveUtil(state.dungeonMap, state.playerX, state.playerY, tx, ty, vis, res.path);
        
        timer.stopTimer(); res.timeMs = timer.getElapsedMs();
        res.totalValue = (res.path.size() > 0) ? 1 : 0;
        return res;
    }

    static Result solveMultiWaypoint(const GameState& state, const std::vector<std::pair<int,int>>& waypoints) {
        Timer timer; timer.startTimer();
        Result res; res.strategy = "Multi-Waypoint Path";
        std::vector<std::pair<int,int>> fullPath;
        int currX = state.playerX, currY = state.playerY;
        int R = state.dungeonMap.size(), C = state.dungeonMap[0].size();

        for (const auto& wp : waypoints) {
            std::vector<std::vector<bool>> vis(R, std::vector<bool>(C, false));
            std::vector<std::pair<int,int>> segment;
            solveUtil(state.dungeonMap, currX, currY, wp.first, wp.second, vis, segment);
            
            if (segment.empty() && !(currX == wp.first && currY == wp.second)) {
                res.totalValue = 0; return res;
            }
            for (size_t i = 0; i < segment.size(); i++) {
                if (i == 0 && !fullPath.empty()) continue;
                fullPath.push_back(segment[i]);
            }
            currX = wp.first; currY = wp.second;
        }
        
        res.path = fullPath;
        res.totalValue = (res.path.size() > 0) ? 1 : 0;
        timer.stopTimer(); res.timeMs = timer.getElapsedMs();
        return res;
    }
};

#endif // BACKTRACKING_CPP