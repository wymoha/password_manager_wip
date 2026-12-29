#pragma once
#include <map>
#include <string>

struct Entry {
    std::string username;
    std::string password;
};

using Vault = std::map<std::string, Entry>;

Vault load();
bool save(const Vault& vault);
bool add(Vault& vault, const std::string& site, const Entry& entry);
const Entry* search(const Vault& vault, const std::string& site);
bool remove(Vault& vault, const std::string& site);
