#pragma once
#include <string>

class Session {
    public:
        std::string username;
        bool authenticated = false;
};