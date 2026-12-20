#pragma once
#include "Settings.hpp"
namespace fs {
// Theme is stored by Geode's settings system (persisted automatically).
// Vanilla => active() == false and every module must do nothing.
struct ThemeManager {
    static bool active() { return Settings::theme() != Theme::Vanilla; }
    static Theme current() { return Settings::theme(); }
    // Re-skin the running PlayLayer (if any) after a setting changed.
    static void refreshLive();
};
}
