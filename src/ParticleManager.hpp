#pragma once
#include <Geode/Geode.hpp>
#include "Settings.hpp"
#include "CollisionTracker.hpp"
namespace fs {
struct Preset { int count; float speedMin, speedMax, life, size; cocos2d::ccColor4F a, b; bool sparks; };
// Pooled particles drawn with a single CCDrawNode per particle (no texture assets needed).
class ParticleManager {
public:
    static ParticleManager& get();
    void attach(cocos2d::CCNode* parent);   // call on level start
    void detach();                          // call on level exit / reset
    void burst(cocos2d::CCPoint pos, Hit hit, Theme theme);
    void tick(float dt);
    void clear();
    static Preset presetFor(Hit hit, Theme theme, Quality q);
private:
    struct P { cocos2d::CCDrawNode* node = nullptr; cocos2d::CCPoint v; float life = 0, maxLife = 0, spin = 0; bool alive = false; };
    static constexpr size_t kMax = 160; // hard cap
    std::vector<P> m_pool;
    cocos2d::CCNode* m_parent = nullptr;
};
}
