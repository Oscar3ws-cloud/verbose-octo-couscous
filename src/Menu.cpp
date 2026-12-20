#include "Menu.hpp"
#include <Geode/Geode.hpp>
#include <Geode/modify/MenuLayer.hpp>
#include <Geode/ui/GeodeUI.hpp>
using namespace geode::prelude;
// Opens the auto-generated, persistent Geode settings popup for this mod (titled with mod name).
class $modify(FSMenu, MenuLayer) {
    bool init() {
        if (!MenuLayer::init()) return false;
        auto btn = CCMenuItemExt::createSpriteExtra(
            ButtonSprite::create("FLESH & STEEL"), [](CCObject*) { openSettingsPopup(Mod::get()); });
        auto menu = CCMenu::create();
        menu->addChild(btn);
        auto win = CCDirector::get()->getWinSize();
        menu->setPosition({win.width - 90.f, 20.f});
        this->addChild(menu);
        return true;
    }
};
namespace fs { void installMenuButton() {} }
