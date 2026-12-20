#include <Geode/Geode.hpp>
#include <Geode/modify/PlayLayer.hpp>
#include "ThemeManager.hpp"
#include "PlayerAppearance.hpp"
#include "DeathEffects.hpp"
#include "ParticleManager.hpp"
#include "CollisionTracker.hpp"
#include "SoundManager.hpp"
#include "Menu.hpp"
using namespace geode::prelude;

namespace fs {
void ThemeManager::refreshLive() {
    if (auto pl = PlayLayer::get()) {
        PlayerAppearance::apply(pl->m_player1);
        PlayerAppearance::apply(pl->m_player2);
        if (!active()) ParticleManager::get().clear();
    }
}
}

class $modify(FSPlayLayer, PlayLayer) {
    struct Fields { bool ready = false; };

    void setupHasCompleted() {
        PlayLayer::setupHasCompleted();
        fs::ParticleManager::get().attach(m_objectLayer);
        fs::PlayerAppearance::resetDamage();
        fs::PlayerAppearance::apply(m_player1);
        fs::PlayerAppearance::apply(m_player2);
        this->schedule(schedule_selector(FSPlayLayer::fsTick));
    }
    void fsTick(float dt) { fs::ParticleManager::get().tick(dt); }

    void destroyPlayer(PlayerObject* player, GameObject* object) {
        // Classify BEFORE the original runs, using the object the game itself passed in.
        auto hit = fs::CollisionTracker::classify(object);
        bool wasDead = player ? player->m_isDead : true;
        PlayLayer::destroyPlayer(player, object);   // original death handling, untouched
        if (!wasDead && player && player->m_isDead) {   // only on a real death (noclip-safe)
            fs::CollisionTracker::remember(hit);
            fs::PlayerAppearance::addDeath();
            fs::DeathEffects::play(this, player, hit);
        }
    }
    void resetLevel() {
        PlayLayer::resetLevel();
        fs::ParticleManager::get().clear();
        fs::PlayerAppearance::apply(m_player1);
        fs::PlayerAppearance::apply(m_player2);
    }
    void onQuit() {
        this->unschedule(schedule_selector(FSPlayLayer::fsTick));
        fs::ParticleManager::get().detach();
        PlayLayer::onQuit();
    }
};

$on_mod(Loaded) {
    // Re-skin live when the theme / damage setting changes; no restart needed.
    listenForSettingChanges<std::string>("theme", [](std::string) { fs::ThemeManager::refreshLive(); });
    listenForSettingChanges<bool>("progressive-damage", [](bool) { fs::ThemeManager::refreshLive(); });
}
