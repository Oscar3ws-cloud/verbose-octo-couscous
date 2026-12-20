#include "Settings.hpp"
using namespace geode::prelude;
namespace fs {
Theme Settings::theme() {
    auto s = Mod::get()->getSettingValue<std::string>("theme");
    if (s == "Gore") return Theme::Gore;
    if (s == "Mechanical") return Theme::Mechanical;
    return Theme::Vanilla;
}
Quality Settings::quality() {
    auto s = Mod::get()->getSettingValue<std::string>("quality");
    if (s == "Low") return Quality::Low;
    if (s == "High") return Quality::High;
    return Quality::Medium;
}
bool Settings::deathEffects() { return Mod::get()->getSettingValue<bool>("death-effects"); }
bool Settings::collisionEffects() { return Mod::get()->getSettingValue<bool>("collision-effects"); }
bool Settings::progressiveDamage() { return Mod::get()->getSettingValue<bool>("progressive-damage"); }
bool Settings::screenEffects() { return Mod::get()->getSettingValue<bool>("screen-effects"); }
bool Settings::trails() { return Mod::get()->getSettingValue<bool>("custom-trails"); }
bool Settings::soundsEnabled() { return Mod::get()->getSettingValue<bool>("sounds-enabled"); }
float Settings::volume() { return static_cast<float>(Mod::get()->getSettingValue<double>("sound-volume")); }
}
