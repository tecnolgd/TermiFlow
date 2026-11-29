#include <sstream>
#include <string>
#include "test_framework.hpp"
#include "theme_manager.hpp"

bool appliesTheme(const std::string& theme) {
    std::ostringstream output;
    std::streambuf* originalOutput = std::cout.rdbuf(output.rdbuf());
    bool applied = changeTheme(theme);
    std::cout.rdbuf(originalOutput);
    return applied;
}

TEST(Theme_ThemeNamesAreCaseInsensitive) {
    ASSERT_TRUE(appliesTheme("dArK"));
}

// Regression test for #80: an unsupported theme must report failure to the caller
// so the invalid value is not saved and no success message is shown
TEST(Theme_ChangeThemeReportsInvalidThemeAsFailure) {
    ASSERT_FALSE(changeTheme("not-a-theme"));
    ASSERT_FALSE(changeTheme(""));
}

TEST(Theme_ActivationControlsThemeAvailability) {
    ASSERT_TRUE(setThemeActive("Nord", false));
    ASSERT_FALSE(changeTheme("Nord"));

    ASSERT_TRUE(setThemeActive("nOrD", true));
    ASSERT_TRUE(appliesTheme("Nord"));

    ASSERT_TRUE(setThemeActive("NORD", false));
    ASSERT_FALSE(changeTheme("Nord"));
    ASSERT_FALSE(setThemeActive("unknown", true));
}
