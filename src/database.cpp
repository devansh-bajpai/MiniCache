#include "database.h"
#include "persistence.h"
#include "auth.h"
#include "role.h"
#include <unordered_map>
#include <mutex>
#include <fstream>
#include <sstream>
#include <stdexcept>
using namespace std;

static mutex dbMutex;

// db[user][key][val]
static unordered_map<string,
    unordered_map<string, string>> db;

void loadDatabase(){
    ifstream file("data/database.aof");
    if(!file.is_open())
    throw runtime_error("Failed to open AOF file");

    string line;
    while(getline(file, line)){
        stringstream ss(line);
        string command, username, key, value, hash;

        ss >> command >> username;

        if(command == "INIT") {
            ss >> hash;
            restoreUser(username, hash, Role::ADMIN);
        }

        else if(command == "CREATEUSER") {
            ss >> hash;
            restoreUser(username, hash, Role::USER);
        }

        else if(command == "DELETEUSER") {
            restoreDeleteUser(username);
            db.erase(username);
        }

        else if(command == "CHANGEPASSWORD") {
            ss >> hash;
            restorePassword(username, hash);
        }

        else if(command == "SET"){
            ss >> key;
            getline(ss >> ws, value);

            if(!userExists(username))
            throw runtime_error("Unknown user in AOF");
        
            db[username][key] = value;
        }

        else if(command == "DEL"){
            ss >> key;
            auto user = db.find(username);

            if(user != db.end())
                user->second.erase(key);
        }
    }
}

bool setKey(const string &username,
            const string &key,
            const string &value){
    lock_guard<mutex> lock(dbMutex);

    if(!appendLog("SET " + username + " " + key + " " + value)) return false;
    db[username][key] = value;

    return true;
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

bool deleteKey(const string &username,
               const string &key){

    lock_guard<mutex> lock(dbMutex);

    auto user = db.find(username);

    if(user == db.end())
        return false;

    if(!user->second.count(key))
        return false;

    if(!appendLog("DEL " + username + " " + key))
        return false;

    user->second.erase(key);

    return true;
}