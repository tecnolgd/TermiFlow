//theme_manager.cpp: Handles theme application logic only
// File I/O for theme persistence is handled by ConfigService
#include "../../include/theme_manager.hpp"
#include <unordered_map>
#ifndef _WIN32
#include <sys/ioctl.h>
#include <unistd.h>
#else
#include <windows.h>
#endif
#include <algorithm>
#include <string>
#include <cctype>
#include <iostream>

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
static bool applyAnsiTheme(const std::string& colorCode) {
    std::cout << colorCode; 

    int rows = 0;
    int cols = 0;
    if (!getTerminalSize(rows, cols)) {
        std::cout << "\033[2J\033[H";
        std::cout.flush();
        return static_cast<bool>(std::cout);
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
    return static_cast<bool>(std::cout);
}
#else
static bool applyAnsiTheme(const std::string& colorCode) {
    HANDLE output = GetStdHandle(STD_OUTPUT_HANDLE);
    DWORD mode = 0;
    if (output == INVALID_HANDLE_VALUE || !GetConsoleMode(output, &mode) ||
        !SetConsoleMode(output, mode | ENABLE_VIRTUAL_TERMINAL_PROCESSING)) {
        return false;
    }

    std::cout << colorCode << "\033[2J\033[H";
    std::cout.flush();
    return static_cast<bool>(std::cout);
}
#endif

static auto findThemeByName(const std::string& theme){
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
    
    it->second.isActive = active;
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
    
bool changeTheme(const std::string& theme) {
    auto it = findThemeByName(theme);
    if (it == themes.end() || !it->second.isActive) {
        std::cerr << "Error: Unknown or inactive theme!\n";
        return false;
    }

    if (!applyAnsiTheme(it->second.themeCode)) {
        std::cerr << "Error: Could not apply theme in this terminal!\n";
        return false;
    }

    return true;
}


