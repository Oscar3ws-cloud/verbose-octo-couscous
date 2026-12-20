#include "SoundManager.hpp"
#include <chrono>
using namespace geode::prelude;
namespace fs {
static const char* name(Sfx s, Theme t) {
    bool g = t == Theme::Gore;
    switch (s) {
        case Sfx::Impact: return g ? "gore_impact.ogg" : "mech_metal_impact.ogg";
        case Sfx::Splash: return g ? "gore_splash.ogg" : "mech_grinding.ogg";
        case Sfx::Death:  return g ? "gore_death.ogg" : "mech_breakdown.ogg";
        case Sfx::Damage: return g ? "gore_damage.ogg" : "mech_spark.ogg";
    }
    return "";
}
void SoundManager::play(Sfx s, Theme theme) {
    if (!Settings::soundsEnabled() || theme == Theme::Vanilla) return;
    // One sound per call site (never per particle) + 50 ms debounce.
    using clk = std::chrono::steady_clock;
    static auto last = clk::now() - std::chrono::seconds(1);
    auto now = clk::now();
    if (now - last < std::chrono::milliseconds(50)) return;
    last = now;
    auto path = Mod::get()->getResourcesDir() / name(s, theme);
    if (!std::filesystem::exists(path)) return;
    FMODAudioEngine::sharedEngine()->playEffect(path.string(), 1.f, 0.f, Settings::volume());
}
}
