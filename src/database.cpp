#include "database.h"
#include "persistence.h"
#include <unordered_map>
#include <mutex>
#include <fstream>
#include <sstream>
using namespace std;

static mutex dbMutex;

// db[user][key][val]
static unordered_map<string,
    unordered_map<string, string>> db;

void loadDatabase(){
    ifstream file("data/database.aof");

    string line;
    while(getline(file, line)){
        stringstream ss(line);
        string command, username, key, value;

        ss >> command >> username >> key;

        if(command == "SET"){
            getline(ss >> ws, value);
            db[username][key] = value;
        }

        else if(command == "DEL"){
            db[username].erase(key);
        }
    }
}

void setKey(const string &username,
            const string &key,
            const string &value){
    lock_guard<mutex> lock(dbMutex);

    db[username][key] = value;
    appendLog("SET " + username + " " + key + " " + value);                
}

optional<string> getKey(const string& username,
                        const string& key) {

    lock_guard<mutex> lock(dbMutex);

    auto user = db.find(username);

    if(user == db.end())
        return nullopt;

    auto entry = user->second.find(key);

    if(entry == user->second.end())
        return nullopt;

    return entry->second;
}

bool deleteKey(const string& username,
               const string& key) {

    lock_guard<mutex> lock(dbMutex);

    if(!db[username].erase(key))
        return false;

    appendLog("DEL " + username + " " + key);

    return true;
}