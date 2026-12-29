#include "vault.hpp"
#include <fstream>
#include <iostream>

Vault load() {
    Vault datamap;
    std::string buffer;
    Entry temp_vault;
    std::string title;

    std::ifstream file("file.csv");
    if (!file) {
        std::cout << "Error has occoured. 'file.csv' either doesn't exist is in the wrong directory.";
        return datamap;
    }

    while (getline(file, buffer)) {
        getline(file, title, '\x1F');
        getline(file, temp_vault.username, '\x1F');
        getline(file, temp_vault.password, '\x1F');
        datamap[title] = {temp_vault};

        file.close();
        return datamap;
    }
    return datamap;
}

bool save(const Vault& datamap) {
  
    std::ofstream file("file.csv");
    if (!file) {
        std::cerr << "Can't open file";
    }

    for (const auto& [site, entry] : datamap) {
        file << site << '\x1F' << entry.username << '\x1F' << entry.password << "\n";
        file.close();
    }
    return true;
}

bool add(Vault& vault, const std::string& site, const Entry& entry) {
    vault[site] = entry;
    return true;
}

const Entry* search(const Vault& vault, const std::string& site ) {
    auto it = vault.find(site);
    if (it != vault.end()) {
    return &it->second;
    }else {
    return nullptr;
    }

}

bool remove(Vault& vault, const std::string& site) {
    auto removed = vault.erase(site);
    return removed == 1;
}
