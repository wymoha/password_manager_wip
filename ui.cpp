#include "ui.hpp"
#include <algorithm>
#include <csignal>
#include <iostream>
#include <termios.h>
#include <unistd.h>

namespace {
const bool fancy = isatty(STDOUT_FILENO);
const std::string mask = "********";
constexpr std::size_t width = 56;
constexpr std::size_t column_limit = 24;
termios saved_terminal;

std::string style(const char* code, const std::string& text) {
    return fancy ? "\033[" + std::string(code) + "m" + text + "\033[0m" : text;
}

std::string bold(const std::string& text) { return style("1", text); }
std::string dim(const std::string& text) { return style("2", text); }

std::string clean(std::string text) {
    std::erase_if(text, [](unsigned char c) { return c < 32 || c == 127; });
    return text;
}

std::size_t length(const std::string& text) {
    return std::count_if(text.begin(), text.end(), [](unsigned char c) { return (c & 0xC0) != 0x80; });
}

std::string fit(const std::string& text, std::size_t size) {
    std::string out = clean(text);
    if (length(out) > size) {
        while (length(out) > size - 3) out.pop_back();
        out += "...";
    }
    return out + std::string(size - length(out), ' ');
}

std::string rule() {
    return "  " + dim(std::string(width, '-')) + "\n";
}

void clear() {
    if (fancy) std::cout << "\033[2J\033[3J\033[H";
}

std::optional<std::string> read_line() {
    std::string line;
    if (!std::getline(std::cin, line)) return std::nullopt;
    return line;
}

void prompt(const std::string& label) {
    std::cout << "  " << bold(label) << dim(" > ") << std::flush;
}

void restore_and_exit(int signal) {
    tcsetattr(STDIN_FILENO, TCSAFLUSH, &saved_terminal);
    _exit(128 + signal);
}

}

namespace ui {

void title(const std::string& text) {
    clear();
    std::cout << "\n  " << bold("PASSWORD MANAGER") << dim("  /  " + text) << "\n" << rule() << "\n";
}

Action menu(std::size_t count) {
    std::string warning;
    while (true) {
        title(std::to_string(count) + (count == 1 ? " entry" : " entries"));
        std::cout << "   " << bold("1") << "   Find an entry\n"
                  << "   " << bold("2") << "   New entry\n"
                  << "   " << bold("3") << "   Delete an entry\n"
                  << "   " << bold("4") << "   List all entries\n\n"
                  << "   " << bold("q") << "   Quit\n\n"
                  << rule();
        if (!warning.empty()) error(warning);
        prompt("choose");

        auto choice = read_line();
        if (!choice || *choice == "q" || *choice == "Q") return Action::Quit;
        if (*choice == "1") return Action::Find;
        if (*choice == "2") return Action::Add;
        if (*choice == "3") return Action::Delete;
        if (*choice == "4") return Action::List;
        warning = "Pick 1, 2, 3, 4 or q.";
    }
}

std::optional<std::string> ask(const std::string& label) {
    while (true) {
        prompt(label);
        auto line = read_line();
        if (!line || line->empty()) return std::nullopt;
        if (line->find(',') == std::string::npos) return line;
        error("Commas are not allowed.");
    }
}

std::optional<std::string> ask_secret(const std::string& label) {
    if (tcgetattr(STDIN_FILENO, &saved_terminal) != 0) return ask(label);

    termios hidden = saved_terminal;
    hidden.c_lflag &= ~static_cast<tcflag_t>(ECHO);
    auto previous_int = std::signal(SIGINT, restore_and_exit);
    auto previous_term = std::signal(SIGTERM, restore_and_exit);
    tcsetattr(STDIN_FILENO, TCSAFLUSH, &hidden);

    auto answer = ask(label);

    tcsetattr(STDIN_FILENO, TCSAFLUSH, &saved_terminal);
    std::signal(SIGINT, previous_int);
    std::signal(SIGTERM, previous_term);
    std::cout << "\n";
    return answer;
}

bool confirm(const std::string& question) {
    std::cout << "\n  " << question << dim(" [y/N] ") << std::flush;
    auto line = read_line();
    return line && (*line == "y" || *line == "Y");
}

void show_entry(const std::string& site, const Entry& entry, bool reveal) {
    std::cout << "\n  " << dim("Name      ") << bold(clean(site)) << "\n"
              << "  " << dim("Username  ") << clean(entry.username) << "\n"
              << "  " << dim("Password  ") << (reveal ? clean(entry.password) : mask) << "\n";
}

void show_list(const Vault& vault) {
    if (vault.empty()) {
        std::cout << "  " << dim("Nothing stored yet.") << "\n";
        return;
    }
    std::cout << "  " << dim(fit("NAME", column_limit) + "  " + fit("USERNAME", column_limit) + "  PASS") << "\n";
    for (const auto& [site, entry] : vault) {
        std::cout << "  " << bold(fit(site, column_limit)) << "  " << fit(entry.username, column_limit)
                  << "  " << dim("****") << "\n";
    }
}

void success(const std::string& text) {
    std::cout << "\n  " << bold("[ok] ") << clean(text) << "\n";
}

void error(const std::string& text) {
    std::cout << "\n  " << bold("[!] ") << clean(text) << "\n";
}

void pause() {
    std::cout << "\n  " << dim("Press Enter to go back.") << std::flush;
    read_line();
}

void goodbye() {
    clear();
    std::cout << "Vault closed.\n";
}

}
