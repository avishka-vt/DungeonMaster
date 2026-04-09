#include "../Common.cpp"
#include <algorithm>
#include <vector>
#include <iostream>
using namespace std;

class Greedy {
public:
    static Result solve(GameState& state) {
        Timer timer;
        timer.startTimer();
        
        Result result;
        result.strategy = "Greedy (Fractional)";
        result.totalValue = 0;
        result.totalWeight = 0;
        result.memoryBytes = state.availableLoot.size() * sizeof(Item);
        
        vector<Item> items = state.availableLoot;
        
       
        sort(items.begin(), items.end(), [](const Item& a, const Item& b) {
            return (double)a.value / a.weight > (double)b.value / b.weight;
        });
        
        int remainingCapacity = state.playerCapacity;
        
        for (const auto& item : items) {
            if (remainingCapacity == 0) 
            break;
            
          
            if (item.weight <= remainingCapacity) {
                result.selectedItems.push_back(item);
                result.totalWeight += item.weight;
                result.totalValue += item.value;
                remainingCapacity -= item.weight;
            }
            else {
               
                double fraction = (double)remainingCapacity / item.weight;
                
                result.totalValue += item.value * fraction;
                result.totalWeight += remainingCapacity;
                
               
                Item partial = item;
                partial.weight = remainingCapacity;
                partial.value = item.value * fraction;
                partial.name += " (partial)";
                
                result.selectedItems.push_back(partial);
                
                remainingCapacity = 0;
            }
        }
        
        timer.stopTimer();
        result.timeMs = timer.getElapsedMs();
        
        return result;
    }
};