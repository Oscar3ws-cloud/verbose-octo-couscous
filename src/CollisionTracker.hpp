#pragma once
#include <Geode/Geode.hpp>
namespace fs {
enum class Hit { Spike, Saw, Wall, Floor, Ceiling, Unknown };
// Classifies from the GameObject the game itself passes to PlayLayer::destroyPlayer.
// Floor/Ceiling are NOT reported by that callback with an object, so they are never
// guessed from position; they resolve to Unknown (safe fallback effect).
struct CollisionTracker {
    static Hit classify(GameObject* obj);
    static void remember(Hit h) { s_last = h; }
    static Hit last() { return s_last; }
private:
    static inline Hit s_last = Hit::Unknown;
};
}
