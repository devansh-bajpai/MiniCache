#include "auth.h"
#include "hashing.h"
#include "role.h"
#include <unordered_map>
#include <mutex>

using namespace std;

static mutex authMutex;
static unordered_map<string, User> users;

bool authenticate(const string &username,
                  const string &password){

    lock_guard<mutex> lock(authMutex);

    auto it = users.find(username);

    if(it == users.end())
        return false;

    return verifyPassword(password, it->second.passwordHash);
}

bool userExists(const string &username){
    lock_guard<mutex> lock(authMutex);

    return users.count(username) > 0;
}

bool isAdmin(const string &username){
    lock_guard<mutex> lock(authMutex);

    auto it = users.find(username);

    return it != users.end()
        && it->second.role == Role::ADMIN;
}

void restoreUser(const string &username,
                 const string &hash,
                 Role role){

    lock_guard<mutex> lock(authMutex);

    users[username] = {hash, role};
}

void restoreDeleteUser(const string &username){
    lock_guard<mutex> lock(authMutex);

    users.erase(username);
}

void restorePassword(const string &username,
                     const string &hash){

    lock_guard<mutex> lock(authMutex);

    users.at(username).passwordHash = hash;
}