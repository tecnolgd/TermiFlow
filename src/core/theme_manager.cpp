//theme_manager.cpp: Handles theme application logic only
// File I/O for theme persistence is handled by ConfigService
#include "../../include/theme_manager.hpp"
#include <unordered_map>
#include <sys/ioctl.h>
#include <unistd.h>
#include <algorithm>
#include <string>
#include <cctype>

std::string toLower(std::string lString){
    std::transform(lString.begin(), lString.end(), lString.begin(),
        [](unsigned char c) { return std::tolower(c); });
    return lString;
}

//"\033[0m\033[38;5;252m\033[48;5;235m" - dark
std::unordered_map<std::string, ThemeConfig> themes = {//\033[47;30m
    {"Dark",       {"\033[0m\033[38;5;252m\033[48;5;235m", true}},
    {"Light",      {"\033[0m\033[38;5;234m\033[48;5;254m", true}},

    // Optional presets (inactive by default; toggle active=true to enable)
    {"Monochrome", {"\033[0m\033[38;5;248m\033[48;5;233m", false}},
    {"Nord",       {"\033[0m\033[38;5;152m\033[48;5;236m", false}},
    {"Gruvbox",    {"\033[0m\033[38;5;223m\033[48;5;236m", false}},
    {"Dracula",    {"\033[0m\033[38;5;255m\033[48;5;235m", false}},
    {"Teal",       {"\033[0m\033[38;5;116m\033[48;5;234m", false}},
    {"Crimson",    {"\033[0m\033[38;5;210m\033[48;5;52m",  false}}
};


#ifndef _WIN32
static bool getTerminalSize(int& rows, int& cols) {
    struct winsize ws;
    if (ioctl(STDOUT_FILENO, TIOCGWINSZ, &ws) == -1 || ws.ws_row == 0 || ws.ws_col == 0) {
        return false;
    }
    rows = ws.ws_row;
    cols = ws.ws_col;
    return true;
}


//handles apply theme operation for linux
static void applyAnsiTheme(const std::string& colorCode) {
    std::cout << colorCode; 

    int rows = 0;
    int cols = 0;
    if (!getTerminalSize(rows, cols)) {
        std::cout << "\033[2J\033[H";
        std::cout.flush();
        return;
    }

    std::cout << "\033[H";
    std::string blankLine(cols, ' ');
    for (int r = 0; r < rows; ++r) {
        std::cout << blankLine;
        if (r < rows - 1) {
            std::cout << '\n';
        }
    }
    std::cout << "\033[H";
    std::cout.flush();
}
#else
static void applyAnsiTheme(const std::string& colorCode) {
    (void)colorCode;
}
#endif

auto findThemeByName(const std::string& theme){
   std::string target = toLower(theme);
    
    for(auto it = themes.begin(); it != themes.end(); it++){
        if(toLower(it->first) == target){
            return it;
        }
    }
    return themes.end();
}

bool setThemeActive(const std::string &theme, bool active){
    auto it = findThemeByName(theme);
    
    if(it == themes.end()){
        return false;
    }
    
    //No baseline implemented as of now, i.e., the dark and light themes can also be deactivated as of now

    if(active){
        std::cout<<"Theme "<<theme<<" is already activated!"<<std::endl;

    }
    else {
        it->second.isActive = true; //set the isActive value to true
    }
    return true;
}
    
void listThemes(){

    std::cout<<"\tAll Themes :"<<std::endl;
    
    for(auto it = themes.begin(); it != themes.end(); it++){
        if(it->second.isActive == true){
            std::cout<<"- "<<it->first<<"[Active]"<<std::endl;
        }
        else {
            std::cout<<"- "<<it->first<<"[Inactive]"<<std::endl;
        }
    }
}
    
bool changeTheme(std::string theme) {
    // Apply theme to terminal (business logic only)
    // Returns false for an unsupported theme so callers can skip saving it
    #ifdef _WIN32
        if (theme == "light") {
            system("cls");
            system("color 70"); // white background with black text
        }
        else if (theme == "dark") {
            system("cls");
            system("color 07"); // black background with white text / default theme
        }
        else {
            std::cerr << "Error: Invalid theme!\n";
            return false;
        }
    #else
        /*
        if (theme == "light") {
            applyAnsiTheme("\033[47;30m"); // white background with black text
        }
        else if (theme == "dark") {
            applyAnsiTheme("\033[40;37m"); // black background with white text / default theme
        }
        else {
            std::cerr << "Error: Invalid theme!\n";
            return false;
            
        }
        */

        auto it = findThemeByName(theme);
        if(it != themes.end() && it->second.isActive){ //works when the theme exists and is currently active
        
            applyAnsiTheme(it->second.themeCode);
        }
        else {
            std::cerr << "Error: Invalid theme!\n";
            return false;
        }
    #endif
    return true;
}


