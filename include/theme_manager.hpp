//header file for theme_manager.cpp
#ifndef THEME_MANAGER_HPP
#define THEME_MANAGER_HPP

#include <iostream>
#include <cstdlib>
#include <string>
#include <sstream>
#include <fstream>

//structure to store theme code and activation status
//planning to use the struct to loop the codes and the name so that the theme gets applied, only if activated using some 0(1) find function
//else another approach could be to use a map or a pair of name and code so its easier ot actiavet rather than remembering the order of the themes saved in the config perhaps
//
struct ThemeConfig {
	std::string themeCode;
	bool isActive;
};

bool changeTheme(std::string theme);
void changeTheme();
void saveThemeToConfig(const std::string& theme);
auto findThemeByName(const std::string& theme);
void listThemes();
bool setThemeActive(const std::string& theme, bool active);
std::string toLower(std::string lString);

#endif
