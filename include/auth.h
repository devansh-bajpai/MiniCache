#pragma once
#include <string>
#include "role.h"

bool authenticate(const std::string &username,
                  const std::string &password);

bool userExists(const std::string &username);

bool isAdmin(const std::string &username);

void restoreUser(const std::string &username,
                 const std::string &hash,
                 Role role);

void restoreDeleteUser(const std::string &username);

void restorePassword(const std::string &username,
                     const std::string &hash);