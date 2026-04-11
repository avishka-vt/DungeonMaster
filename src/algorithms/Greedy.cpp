#ifndef GREEDY_CPP
#define GREEDY_CPP

#include "../Common.cpp"
#include <algorithm>
#include <vector>
#include <iostream>
#include "Hashing.cpp"

using namespace std;

class Greedy {
public:
    // ✅ Matches teammate's logic + project conventions
    static Result solve(const GameState& state) {
        Timer timer;
        timer.startTimer();
        
        Result result;
        result.strategy = "Greedy (Fractional)";
        result.totalValue = 0;
        result.totalWeight = 0;
        result.memoryBytes = state.availableLoot.size() * sizeof(Item);
        
        // Filter only uncollected items
        vector<Item> items;
        for(const auto& it : state.availableLoot) {
            if(!it.collected) items.push_back(it);
        }
        
        // Sort by value/weight ratio (descending)
        sort(items.begin(), items.end(), [](const Item& a, const Item& b) {
            return (double)a.value / a.weight > (double)b.value / b.weight;
        });
        
        int remainingCapacity = state.playerCapacity - Hashing::getTotalWeight(state);
        if(remainingCapacity <= 0) {
            timer.stopTimer();
            result.timeMs = timer.getElapsedMs();
            return result;
        }
        
        for (const auto& item : items) {
            if (remainingCapacity <= 0) break;
            
            if (item.weight <= remainingCapacity) {
                // ✅ Take full item
                result.selectedItems.push_back(item);
                result.totalWeight += item.weight;
                result.totalValue += item.value;
                remainingCapacity -= item.weight;
            } else {
                // ✅ Take fractional part
                double fraction = (double)remainingCapacity / item.weight;
                
                result.totalValue += (int)(item.value * fraction);
                result.totalWeight += remainingCapacity;
                
                Item partial = item;
                partial.weight = remainingCapacity;
                partial.value = (int)(item.value * fraction);
                partial.name += " (partial)";
                
                result.selectedItems.push_back(partial);
                
                // ✅ Store exact weight for gameplay collection
                result.collectAmounts[item.id] = remainingCapacity;
                
                remainingCapacity = 0;
            }
        }
        
        timer.stopTimer();
        result.timeMs = timer.getElapsedMs();
        return result;
    }
};

#endif // GREEDY_CPP