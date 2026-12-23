#include "server.h"
#include "database.h"
#include "persistence.h"
#include <iostream>
#include <filesystem>
#include "hashing.h"
using namespace std;

bool initialize(){
    if(filesystem::exists("data/database.aof")) {
        cerr << "Database already exists!\n";
        return false;
    }

    filesystem::create_directories("data");

    string username, password;

    cout << "Enter administrator username: ";
    cin >> username;

    cout << "Enter password: ";
    cin >> password;

    string hash = hashPassword(password);
    if(!appendLog("INIT " + username + " " + hash)){
        cerr << "Initialization failed\n";
        return false;
    }

    cout << "Database initialized successfully!\n";

    return true;
}

int main(int argc, char* argv[]) {
    if(argc == 2 && string(argv[1]) == "--init"){
        return initialize() ? 0 : 1;
    }

    if(argc != 1) {
        cerr << "Invalid arguments\n";
        return 1;
    }

    loadDatabase();
    return startServer(8080);
}