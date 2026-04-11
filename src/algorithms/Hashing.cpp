#ifndef HASHING_CPP
#define HASHING_CPP

#include "../Common.cpp"
#include <iostream>
#include <iomanip>

class Hashing {
public:
    static bool addItem(GameState& state, const Item& item) {
        if (getTotalWeight(state) + item.weight > state.playerCapacity) return false;
        state.inventory[item.id] = item;
        state.itemsCollected++;
        return true;
    }

    static bool removeItem(GameState& state, const std::string& id) {
        auto it = state.inventory.find(id);
        if (it != state.inventory.end()) {
            state.inventory.erase(it);
            return true;
        }
        return false;
    }

    static int getTotalWeight(const GameState& state) {
        int w = 0;
        for (const auto& p : state.inventory) w += p.second.weight;
        return w;
    }

    static int getTotalValue(const GameState& state) {
        int v = 0;
        for (const auto& p : state.inventory) v += p.second.value;
        return v - state.hintPenalty; // ✅ Deduct hint costs
    }

    static std::vector<Item> getInventoryVector(const GameState& state) {
        std::vector<Item> v;
        v.reserve(state.inventory.size());
        for (const auto& p : state.inventory) v.push_back(p.second);
        return v;
    }

    static void printInventory(const GameState& state) {
        std::cout << "\n========== INVENTORY ==========" << std::endl;
        std::cout << "Capacity: " << getTotalWeight(state) << " / " 
                  << state.playerCapacity << " kg" << std::endl;
        std::cout << "Profit: " << getTotalValue(state) << " / " 
                  << state.targetProfit << " gold (target)" << std::endl;
        std::cout << "Items: " << state.inventory.size() << std::endl;
        if (state.inventory.empty()) {
            std::cout << "[Empty]" << std::endl;
        } else {
            std::cout << "+----------------+--------+-------+" << std::endl;
            std::cout << "| Name           | Weight | Value |" << std::endl;
            std::cout << "+----------------+--------+-------+" << std::endl;
            for (const auto& p : state.inventory) {
                const Item& item = p.second;
                std::cout << "| " << std::left << std::setw(14) << item.name 
                          << "| " << item.weight << "kg   | " << item.value << "g  |" << std::endl;
            }
            std::cout << "+----------------+--------+-------+" << std::endl;
        }
    }
};

#endif // HASHING_CPP