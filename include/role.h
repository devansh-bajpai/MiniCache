#pragma once
#include <string.h>

enum class Role {
    USER,
    ADMIN    
};

class User {
    public:
        std::string passwordHash;
        Role role;
};