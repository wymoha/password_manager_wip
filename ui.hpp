#pragma once
#include "vault.hpp"
#include <optional>
#include <string>

namespace ui {

enum class Action { Find, Add, Delete, List, Quit };

Action menu(std::size_t count);
void title(const std::string& text);
std::optional<std::string> ask(const std::string& label);
std::optional<std::string> ask_secret(const std::string& label);
bool confirm(const std::string& question);
void show_entry(const std::string& site, const Entry& entry, bool reveal);
void show_list(const Vault& vault);
void success(const std::string& text);
void error(const std::string& text);
void pause();
void goodbye();

}
