#ifndef FILEIO_CPP
#define FILEIO_CPP

#include "../Common.cpp"
#include <fstream>
#include <sstream>
#include <iostream>

using namespace std;

class FileIO {
public:
    static void loadItems(const string& filename, vector<Item>& items) {
        ifstream file(filename);
        if (!file.is_open()) {
            cerr << "[Warning] Could not open " << filename << endl;
            return;
        }
        
        string line;
        getline(file, line); // Skip header
        
        while (getline(file, line)) {
            if (line.empty()) continue;
            
            stringstream ss(line);
            string token;
            Item item;
            
            // Parse CSV: ID,Name,Weight,Value,Type
            getline(ss, item.id, ',');
            getline(ss, item.name, ',');
            
            getline(ss, token, ',');
            item.weight = stoi(token);
            
            getline(ss, token, ',');
            item.value = stoi(token);
            
            getline(ss, item.type, ',');
            
            item.roomX = -1;
            item.roomY = -1;
            item.collected = false;
            
            items.push_back(item);
        }
        
        file.close();
        cout << "[OK] Loaded " << items.size() << " items" << endl;
    }
    
    static void loadMap(const string& filename, vector<vector<char>>& map) {
        ifstream file(filename);
        if (!file.is_open()) return;
        string line;
        while (getline(file, line)) {
            map.push_back(vector<char>(line.begin(), line.end()));
        }
        file.close();
    }
};

#endif // FILEIO_CPP