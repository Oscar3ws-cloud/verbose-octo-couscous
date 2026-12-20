#pragma once
#include <Geode/Geode.hpp>
#include "Settings.hpp"
namespace fs {
enum class Sfx { Impact, Splash, Death, Damage };
// Loads resources/sounds/<theme>_<name>.ogg. Missing files are skipped silently (documented in README).
struct SoundManager {
    static void play(Sfx s, Theme theme);
private:
    static inline float s_lastPlayed = -1.f;
};
}
