#ifndef DP_CPP
#define DP_CPP

#include "../Common.cpp"
#include <vector>
#include <iostream>
#include <algorithm>
#include "Hashing.cpp"

class DynamicProgramming {
public:
    static Result solve(const GameState& state) {
        Timer timer; timer.startTimer();
        Result res; res.strategy = "0/1 Knapsack (DP)";
        
        std::vector<Item> pool = state.availableLoot;
        if(pool.empty()) pool = Hashing::getInventoryVector(state);
        
        // Filter uncollected
        std::vector<Item> items;
        for(const auto& it : pool) if(!it.collected) items.push_back(it);
        
        int n = items.size();
        int C = state.playerCapacity - Hashing::getTotalWeight(state);
        if(C <= 0) { timer.stopTimer(); res.timeMs = timer.getElapsedMs(); return res; }
        
        std::vector<std::vector<int>> dp(n+1, std::vector<int>(C+1, 0));
        for (int i=1; i<=n; i++) {
            for (int w=0; w<=C; w++) {
                if (items[i-1].weight <= w)
                    dp[i][w] = std::max(items[i-1].value + dp[i-1][w-items[i-1].weight], dp[i-1][w]);
                else 
                    dp[i][w] = dp[i-1][w];
            }
        }
        
        res.totalValue = dp[n][C];
        int w = C;
        for (int i=n; i>0 && w>0; i--) {
            if (dp[i][w] != dp[i-1][w]) {
                res.selectedItems.push_back(items[i-1]);
                res.totalWeight += items[i-1].weight;
                w -= items[i-1].weight;
            }
        }
        timer.stopTimer(); res.timeMs = timer.getElapsedMs();
        return res;
    }
};

#endif // DP_CPP