#pragma once
#include <string>
#include <optional>

void loadDatabase();

bool setKey(const std::string &username,
            const std::string &key,
            const std::string &value);

std::optional<std::string> getKey(
    const std::string &username,
    const std::string &key
);

bool deleteKey(
    const std::string &username,
    const std::string &key);