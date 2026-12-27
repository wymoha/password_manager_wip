#pragma GCC diagnostic ignored "-Wreturn-type"
#include <iostream>
#include <map>
#include <fstream>
#include <limits>
struct Entry{
    std::string password;
    std::string username;


};

std::map<std::string, Entry> vault;
bool pull_entries(std::map<std::string,Entry> datamap);
bool save_entries(std::map<std::string,Entry> datamap,std::string site);
bool init_entry();





int main(){

    int options = 0;
    bool running = true;

    
    while (running) {
        std::cout << "PASSWORD MANAGER" << "\n";
        std::cout << "1: FIND" << "\n" << "2: NEW ENTRY " << "\n" << "3: DELETE" << "\n" << "4: DISPLAY ENTRY" << "\n" << "____________________________" << "\n";
        std::cin >> options;
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(),'\n');
        switch (options) {
        case 1:
            std::cout << "Finding." << "\n"; break;

        case 2:
            init_entry(); break;

        case 3:
            std::cout << "Deleting entry" << "\n"; break;
        case 4:
            pull_entries(vault); break;
            
        default:
            std::cout << "Invalid option!" << "\n";
        }
        running = false;
    }


    
    return 0;};


bool init_entry(){

   
    std::string site;

    Entry entry;


    std::cout << "entry name? ";
    std::getline(std::cin,site);
    std::cout << "Username: ";
    std::getline(std::cin,entry.username);
    std::cout << "Password: ";
    std::getline(std::cin,entry.password);

    vault[site] = entry;
    
    bool check_saved = save_entries(vault, site);

    if (check_saved == true) {
    std::cout << "Saved!" << "\n";
    }else{std::cout << "An error has occoured." << "\n";}
    return false;
};


bool pull_entries(std::map<std::string,Entry> datamap){
std::string buffer;
Entry temp_vault;
std::string title;




std::ifstream file("file.csv");
if (!file) {
std::cout << "Error has occoured. 'file.csv' either doesn't exist is in the wrong directory.";
return true;
}


while(getline(file,buffer)){
    getline(file, title, ',');
    getline(file, temp_vault.username, ',');
    getline(file, temp_vault.password, ',');
    datamap[title] = {temp_vault};

    for (const auto& [site, Entry] : datamap) {
        std::cout << site << "," << Entry.username << "," << Entry.password << "\n"; }
    file.close();
    return false; 
}
return true;
}


bool save_entries(std::map<std::string,Entry> datamap,std::string site){


    std::ofstream file("file.csv");
    if (!file) {
    std::cerr << "Can't open file";};

    for (const auto& [site, Entry] : datamap) {
        file << site << "," << Entry.username << "," << Entry.password << "\n";
        file.close();
    }
    return true;

}
