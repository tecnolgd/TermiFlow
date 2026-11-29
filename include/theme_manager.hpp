//header file for theme_manager.cpp
#ifndef THEME_MANAGER_HPP
#define THEME_MANAGER_HPP

#include <iostream>
#include <cstdlib>
#include <string>
#include <sstream>
#include <fstream>

struct ThemeConfig {
	std::string themeCode;
	bool isActive;
};

bool changeTheme(const std::string& theme);
void listThemes();
bool setThemeActive(const std::string& theme, bool active);
std::string toLower(std::string lString);

#endif
