#include "../Common.cpp"  // ← ADD THIS
#include <vector>
#include <iostream>
using namespace std;

class DynamicProgramming {
public:
    static Result solve(GameState& state) {
        Timer timer;
        timer.startTimer();
        
        Result result;
        result.strategy = "Dynamic Programming";
        result.totalValue = 0;
        result.totalWeight = 0;
        
        int n = state.availableLoot.size();
        int C = state.playerCapacity;
        
        ::vector<::vector<int>> B(n + 1, ::vector<int>(C + 1, 0));
        
        for (int w = 0; w <= C; w++) {
            B[0][w] = 0;
        }
        
        for (int i = 1; i <= n; i++) {
            B[i][0] = 0;
        }
        
        for (int i = 1; i <= n; i++) {
            for (int w = 0; w <= C; w++) {
                int wi = state.availableLoot[i-1].weight;
                int vi = state.availableLoot[i-1].value;
                
                if (wi <= w) {
                    if (vi + B[i-1][w-wi] > B[i-1][w]) {
                        B[i][w] = vi + B[i-1][w-wi];
                    } else {
                        B[i][w] = B[i-1][w];
                    }
                } else {
                    B[i][w] = B[i-1][w];
                }
            }
        }
        
        result.totalValue = B[n][C];
        result.memoryBytes = n * C * sizeof(int);
        
        int w = C;
        for (int i = n; i > 0 && w > 0; i--) {
            if (B[i][w] != B[i-1][w]) {
                result.selectedItems.push_back(state.availableLoot[i-1]);
                result.totalWeight += state.availableLoot[i-1].weight;
                w -= state.availableLoot[i-1].weight;
            }
        }
        
        timer.stopTimer();
        result.timeMs = timer.getElapsedMs();
        
        return result;
    }
};