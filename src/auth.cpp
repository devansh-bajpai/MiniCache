#include "auth.h"
#include <unordered_map>
#include <mutex>
using namespace std;

// Globally declared static is not accessible from other .cpp files
static mutex authMutex;
static unordered_map<string, string> users = {
    {"devansh", "pass123"},
    {"rahul", "pass456"}
};

// const prevents changes to original references
bool authenticate(const string &username, const string &password){
    lock_guard<mutex> lock(authMutex);

    // mp.at() returns std::out_of_range if key doesn't exist, mp[] creates default (key, value)
    return users.count(username) && users.at(username) == password;
}