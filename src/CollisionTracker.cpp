#include "CollisionTracker.hpp"
#include <algorithm>
using namespace geode::prelude;
namespace fs {
// Best-effort saw object IDs (decorative-rotating hazards). Anything else hazardous = spike.
// NOTE: this ID list is from community knowledge, not from the bindings: verify in-game.
static constexpr int SAW_IDS[] = {88, 89, 98, 183, 184, 185, 186, 187, 188,
                                  397, 398, 399, 675, 676, 677, 678, 679, 680, 740, 741, 742};
Hit CollisionTracker::classify(GameObject* obj) {
    if (!obj) return Hit::Unknown;
    switch (obj->m_objectType) {
        case GameObjectType::Hazard: {
            int id = obj->m_objectID;
            return std::find(std::begin(SAW_IDS), std::end(SAW_IDS), id) != std::end(SAW_IDS)
                ? Hit::Saw : Hit::Spike;
        }
        case GameObjectType::Solid: return Hit::Wall;
        default: return Hit::Unknown;
    }
}
}
