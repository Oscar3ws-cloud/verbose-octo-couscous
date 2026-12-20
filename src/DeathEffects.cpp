#include "DeathEffects.hpp"
#include "ParticleManager.hpp"
#include "SoundManager.hpp"
#include "Settings.hpp"
using namespace geode::prelude;
namespace fs {
void DeathEffects::play(PlayLayer* pl, PlayerObject* player, Hit hit) {
    auto theme = Settings::theme();
    if (theme == Theme::Vanilla || !Settings::deathEffects() || !pl || !player) return;
    if (!Settings::collisionEffects()) hit = Hit::Unknown;
    // Convert the player's position into the object layer's space (particles live there).
    auto pos = player->getPosition();
    ParticleManager::get().burst(pos, hit, theme);
    SoundManager::play(hit == Hit::Saw ? Sfx::Splash : Sfx::Impact, theme);
    if (Settings::screenEffects()) {
        auto flash = CCLayerColor::create(theme == Theme::Gore ? ccColor4B{140, 0, 10, 90}
                                                               : ccColor4B{255, 160, 30, 70});
        flash->runAction(CCSequence::create(CCFadeOut::create(0.25f), CCRemoveSelf::create(), nullptr));
        pl->addChild(flash, 9999);
    }
}
}
