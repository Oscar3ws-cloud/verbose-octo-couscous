#pragma once
#include <Geode/Geode.hpp>
#include "Settings.hpp"
namespace fs {
// Adds a themed CCDrawNode overlay child to a PlayerObject. Never touches the player's own
// sprites, so every gamemode keeps its original animation, position and physics.
struct PlayerAppearance {
    static void apply(PlayerObject* p);   // add / rebuild overlay for current theme + damage stage
    static void remove(PlayerObject* p);  // Vanilla / cleanup
    static void addDeath() { ++s_deaths; }
    static void resetDamage() { s_deaths = 0; }
    static int stage();                   // 0..3, separate from the game's own death system
private:
    static inline int s_deaths = 0;
};
}
