#include "ParticleManager.hpp"
using namespace geode::prelude;
namespace fs {
ParticleManager& ParticleManager::get() { static ParticleManager i; return i; }

Preset ParticleManager::presetFor(Hit hit, Theme theme, Quality q) {
    float qm = q == Quality::Low ? 0.5f : q == Quality::High ? 1.6f : 1.f;
    bool gore = theme == Theme::Gore;
    ccColor4F a = gore ? ccColor4F{0.55f, 0.02f, 0.05f, 1} : ccColor4F{0.6f, 0.62f, 0.66f, 1};
    ccColor4F b = gore ? ccColor4F{0.9f, 0.1f, 0.12f, 1} : ccColor4F{1.f, 0.65f, 0.1f, 1};
    Preset p{14, 60, 220, 0.6f, 3.f, a, b, !gore};
    switch (hit) {
        case Hit::Spike:   p.count = 12; p.speedMax = 260; p.size = 2.5f; break;
        case Hit::Saw:     p.count = 18; p.speedMax = 300; p.life = 0.5f; break;
        case Hit::Wall:    p.count = 22; p.speedMin = 80; p.speedMax = 200; p.size = 4.f; p.life = 0.8f; break;
        case Hit::Floor:   p.count = 14; p.speedMax = 180; break;
        case Hit::Ceiling: p.count = 12; p.speedMax = 180; break;
        default:           p.count = 10; break; // safe fallback
    }
    p.count = std::max(2, static_cast<int>(p.count * qm));
    return p;
}

void ParticleManager::attach(CCNode* parent) {
    detach();
    m_parent = parent;
    fs::ParticleManager::get().attach(m_objectLayer);
    for (auto& p : m_pool) {
        p.node = CCDrawNode::create();
        p.node->retain();
        p.node->setVisible(false);
        parent->addChild(p.node, 1000);
    }
}
void ParticleManager::detach() {
    for (auto& p : m_pool) if (p.node) { p.node->removeFromParent(); p.node->release(); }
    m_pool.clear();
    m_parent = nullptr;
}
void ParticleManager::clear() {
    for (auto& p : m_pool) { p.alive = false; if (p.node) p.node->setVisible(false); }
}
void ParticleManager::burst(CCPoint pos, Hit hit, Theme theme) {
    if (!m_parent) return;
    auto pr = presetFor(hit, theme, Settings::quality());
    int spawned = 0;
    for (auto& p : m_pool) {
        if (spawned >= pr.count) break;
        if (p.alive) continue;
        float ang = (rand() % 360) * 0.0174533f;
        float spd = pr.speedMin + (rand() % 1000) / 1000.f * (pr.speedMax - pr.speedMin);
        p.v = ccp(cosf(ang) * spd, sinf(ang) * spd);
        p.maxLife = p.life = pr.life * (0.6f + (rand() % 100) / 150.f);
        p.spin = ((rand() % 200) - 100) * 3.f;
        bool useB = (rand() % 2) == 0;
        p.node->clear();
        p.node->drawDot({0, 0}, pr.size * (0.7f + (rand() % 100) / 150.f), useB ? pr.b : pr.a);
        p.node->setPosition(pos);
        p.node->setRotation(rand() % 360);
        p.node->setVisible(true);
        p.alive = true;
        ++spawned;
    }
}
void ParticleManager::tick(float dt) {
    for (auto& p : m_pool) {
        if (!p.alive) continue;
        p.life -= dt;
        if (p.life <= 0) { p.alive = false; p.node->setVisible(false); continue; }
        p.v.y -= 500.f * dt; // visual gravity only
        p.node->setPosition(p.node->getPosition() + p.v * dt);
        p.node->setRotation(p.node->getRotation() + p.spin * dt);
        p.node->setScale(0.4f + 0.6f * (p.life / p.maxLife));
    }
}
}
