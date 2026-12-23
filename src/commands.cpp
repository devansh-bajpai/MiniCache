#include "commands.h"
#include "database.h"
#include "auth.h"
#include <sstream>

using namespace std;

string executeCommand(string input, Session& session) {
    stringstream ss(input);
    string command, key, value;

    ss >> command;

    if(command == "AUTH") {
        string username, password;

        if(!(ss >> username >> password))
            return "ERR Invalid arguments\n";

        if(!authenticate(username, password))
            return "ERR Invalid credentials\n";

        session.username = username;
        session.authenticated = true;

        return "OK\n";
    }

    if(!session.authenticated)
        return "ERR Authentication required\n";

    if(command == "SET") {
        if(!(ss >> key >> value))
            return "ERR Invalid arguments\n";

        if(!setKey(session.username, key, value))
            return "ERR Persistence failed\n";

        return "OK\n";
    }

    if(command == "GET") {
        if(!(ss >> key))
            return "ERR Missing key\n";

        auto result = getKey(session.username, key);

        return result.has_value()
            ? result.value() + "\n"
            : "NULL\n";
    }

    if(command == "DEL") {
        if(!(ss >> key))
            return "ERR Missing key\n";

        if(!deleteKey(session.username, key))
            return "ERR Deletion failed\n";

        return "OK\n";
    }

    return "ERR Unknown command\n";
}