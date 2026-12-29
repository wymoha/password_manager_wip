#include "ui.hpp"
#include "vault.hpp"

namespace {

void find_entry(const Vault& vault) {
    ui::title("find");
    auto site = ui::ask("name");
    if (!site) return;

    const Entry* entry = search(vault, *site);
    if (!entry) {
        ui::error("No entry named '" + *site + "'.");
    } else {
        ui::show_entry(*site, *entry, false);
        if (ui::confirm("Show the password?")) {
            ui::title("find");
            ui::show_entry(*site, *entry, true);
        }
    }
    ui::pause();
}

void new_entry(Vault& vault) {
    ui::title("new entry");
    auto site = ui::ask("name");
    if (!site) return;
    if (vault.contains(*site) && !ui::confirm("That name exists. Overwrite it?")) return;

    auto username = ui::ask("username");
    if (!username) return;
    auto password = ui::ask_secret("password");
    if (!password) return;

    if (add(vault, *site, {*username, *password}) && save(vault)) {
        ui::success("Saved '" + *site + "'.");
    } else {
        ui::error("Could not save the entry.");
    }
    ui::pause();
}

void delete_entry(Vault& vault) {
    ui::title("delete");
    auto site = ui::ask("name");
    if (!site || !ui::confirm("Delete '" + *site + "'?")) return;

    if (remove(vault, *site) && save(vault)) {
        ui::success("Deleted '" + *site + "'.");
    } else {
        ui::error("Nothing was deleted.");
    }
    ui::pause();
}

void list_entries(const Vault& vault) {
    ui::title("all entries");
    ui::show_list(vault);
    ui::pause();
}

}

int main() {
    Vault vault = load();

    while (true) {
        switch (ui::menu(vault.size())) {
            case ui::Action::Find: find_entry(vault); break;
            case ui::Action::Add: new_entry(vault); break;
            case ui::Action::Delete: delete_entry(vault); break;
            case ui::Action::List: list_entries(vault); break;
            case ui::Action::Quit: ui::goodbye(); return 0;
        }
    }
}
