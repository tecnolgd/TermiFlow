// Implementation of ApplicationService
// Handles core business logic and application orchestration
#include "../../include/application_service.hpp"
#include "../../include/command_handler.hpp"
#include "../../include/history.hpp"
#include "../../include/launch.hpp"
#include "../../include/shortcuts.hpp"
#include "../../include/system_stats.hpp"
#include <iostream>
#include <list>

ApplicationService::ApplicationService()
    : configService("config/termiflow.conf") {}

void ApplicationService::initialize() {
  std::string theme = getCurrentTheme();
  ::setThemeActive(theme, true);

  if (shouldApplyAutoTheme()) {
    changeTheme(theme);
  }
}

void ApplicationService::run() {
  try {
    while (true) {
      uiService.displayMainMenu();
      char choice = uiService.getMenuChoice();

      switch (choice) {
      case '1':
        launchApp();
        break;
      case '2':
        shortcutInteractive();
        break;
      case '3':
        uiService.displayMessage(
            ">> Not available for the current version. <<");
        break;
      case '4':
        handleThemeChange();
        break;
      case '5':
        uiService.displayMessage(
            ">> Not available for the current version. <<");
        break;
      case '6':
        historyInteractive();
        break;
      case '7':
        statsInteractive();
        break;
      case '8':
        uiService.displayMessage(
            ">> Not available for the current version. <<");
        break;
      case '9':
        cmdHandler();
        break;
      case '0':
        uiService.displayMessage("Application terminated..\nHave a nice day!");
        return;
      default:
        uiService.displayError("Invalid option! Try again.");
      }
    }
  } catch (const std::exception &e) {
    uiService.displayError(e.what());
  }
}

void ApplicationService::launchApp() { ::launchApp(); }

void ApplicationService::shortcutInteractive() { ::shortcutInteractive(); }

void ApplicationService::historyInteractive() { ::historyInteractive(); }

void ApplicationService::statsInteractive() {
  uiService.displayMessage("Stats loading...");
  uiService.displayMessage(">>>>>>>>>>>>>> ");
  uiService.displayMessage(SystemStats::getCPU_Usage());
  uiService.displayMessage(SystemStats::getMemoryUsage());
  uiService.displayMessage(SystemStats::getUptime());
}

void ApplicationService::cmdHandler() { ::cmdHandler(*this); }

bool ApplicationService::changeTheme(const std::string &theme) {
  return ::changeTheme(theme);
}

void ApplicationService::handleThemeChange() {
  std::string option = uiService.getUserInput(
      "Theme action (activate/deactivate/list/change): ");
  if (option == "change") {
    std::string theme = uiService.getThemeInput();
    if (applyAndSaveTheme(theme)) {
      uiService.displaySuccess("Theme changed successfully!");
    }
    return;
  }

  if (option == "activate" || option == "deactivate") {
    std::string theme = uiService.getThemeInput();
    bool active = option == "activate";
    if (setThemeActive(theme, active)) {
      uiService.displaySuccess("Theme " + theme +
                               (active ? " activated." : " deactivated."));
    }
    return;
  }

  if (option == "list") {
    listTheme();
    return;
  }

  uiService.displayError("Unknown theme action: " + option);
}

bool ApplicationService::shouldApplyAutoTheme() {
  return configService.getValue("behavior.auto_apply_theme", "true") == "true";
}

bool ApplicationService::applyAndSaveTheme(const std::string &theme) {
  if (!changeTheme(theme)) {
    return false;
  }

  configService.setValue("user_interface.theme", theme);
  configService.saveConfig();

  return true;
}
void ApplicationService::listTheme() {
  listThemes();
}

bool ApplicationService::setThemeActive(const std::string &theme, bool active) {
  if (!active && toLower(theme) == toLower(getCurrentTheme())) {
    uiService.displayError("The currently selected theme cannot be deactivated.");
    return false;
  }

  if (!::setThemeActive(theme, active)) {
    uiService.displayError("Unknown theme: " + theme);
    return false;
  }

  return true;
}
std::string ApplicationService::getCurrentTheme() {
  return configService.getValue("user_interface.theme", "dark");
}
