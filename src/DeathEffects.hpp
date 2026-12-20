#pragma once
#include <Geode/Geode.hpp>
#include "CollisionTracker.hpp"
namespace fs {
struct DeathEffects {
    // Purely additive: called AFTER the original destroyPlayer has run.
    static void play(PlayLayer* pl, PlayerObject* player, Hit hit);
};
}
