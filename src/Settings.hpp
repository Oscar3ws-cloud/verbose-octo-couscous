#pragma once
#include <Geode/Geode.hpp>
namespace fs {
enum class Theme { Gore = 0, Mechanical = 1, Vanilla = 2 };
enum class Quality { Low, Medium, High };
struct Settings {
    static Theme theme();
    static Quality quality();
    static bool deathEffects();
    static bool collisionEffects();
    static bool progressiveDamage();
    static bool screenEffects();
    static bool trails();
    static bool soundsEnabled();
    static float volume();
};
}
