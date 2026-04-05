#include "../Common.cpp"  // ← ADD THIS
#include <algorithm>
#include <iostream>
using namespace std; 

class Greedy {
public:
    static Result solve(GameState& state) {
        Timer timer;
        timer.startTimer();
        
        Result result;
        result.strategy = "Greedy";
        result.totalValue = 0;
        result.totalWeight = 0;
        result.memoryBytes = state.availableLoot.size() * sizeof(Item);
        
        vector<Item> solution;
        vector<Item> a = state.availableLoot;
        int n = a.size();
        
        sort(a.begin(), a.end(), [](const Item& x1, const Item& x2) {
            double r1 = (double)x1.value / x1.weight;
            double r2 = (double)x2.value / x2.weight;
            return r1 > r2;
        });
        
        for (int i = 0; i < n; i++) {
            Item x = a[i];
            bool feasible = (result.totalWeight + x.weight <= state.playerCapacity);
            
            if (feasible) {
                solution.push_back(x);
                result.totalValue += x.value;
                result.totalWeight += x.weight;
            }
        }
        
        result.selectedItems = solution;
        timer.stopTimer();
        result.timeMs = timer.getElapsedMs();
        
        return result;
    }
};