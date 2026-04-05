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
        getline(file, line); // Skip header line
        
        while (getline(file, line)) {
            stringstream ss(line);
            Item item;
            string token;
            
            // Parse each comma-separated value
            getline(ss, token, ','); item.id = token;
            getline(ss, token, ','); item.name = token;
            getline(ss, token, ','); item.weight = stoi(token);
            getline(ss, token, ','); item.value = stoi(token);
            getline(ss, token, ','); item.type = token;
            
            items.push_back(item);
        }
        
        file.close();
        cout << "[OK] Loaded " << items.size() << " items" << endl;
    }
    
    static void loadMap(const string& filename, vector<vector<char>>& map) {
        ifstream file(filename);
        if (!file.is_open()) {
            cerr << "[Warning] Could not open " << filename << endl;
            return;
        }
        
        string line;
        while (getline(file, line)) {
            vector<char> row(line.begin(), line.end());
            map.push_back(row);
        }
        
        file.close();
    }
};