#include "PlayerAppearance.hpp"
using namespace geode::prelude;
namespace fs {
constexpr int OVERLAY_TAG = 0x46534F56; // "FSOV"
int PlayerAppearance::stage() {
    if (!Settings::progressiveDamage()) return 0;
    return std::min(3, s_deaths / 3);
}
void PlayerAppearance::remove(PlayerObject* p) {
    if (p) p->removeChildByTag(OVERLAY_TAG);
}
void PlayerAppearance::apply(PlayerObject* p) {
    if (!p) return;
    remove(p);
    auto theme = Settings::theme();
    if (theme == Theme::Vanilla) return;
    auto d = CCDrawNode::create();
    d->setTag(OVERLAY_TAG);
    d->setZOrder(10);
    // Position at the centre of the player's content box, in the child's local space.
    auto sz = p->getContentSize();
    CCPoint c = {sz.width / 2, sz.height / 2};
    bool gore = theme == Theme::Gore;
    int st = stage();
    // Base theme marks: gore = veins, mechanical = rivets + glowing eye.
    ccColor4F vein = gore ? ccColor4F{0.6f, 0.03f, 0.06f, 0.85f} : ccColor4F{0.7f, 0.72f, 0.75f, 0.9f};
    ccColor4F hot  = gore ? ccColor4F{0.9f, 0.1f, 0.12f, 0.9f}  : ccColor4F{0.2f, 0.6f, 1.f, 0.95f};
    if (gore) {
        CCPoint a[] = {{c.x - 8, c.y - 8}, {c.x - 2, c.y}, {c.x + 6, c.y + 8}};
        for (int i = 0; i < 2; ++i) d->drawSegment(a[i], a[i + 1], 0.8f, vein);
    } else {
        for (float dx : {-8.f, 8.f}) for (float dy : {-8.f, 8.f}) d->drawDot({c.x + dx, c.y + dy}, 1.2f, vein);
        d->drawDot({c.x, c.y + 2}, 2.2f, hot); // glowing eye
    }
    // Damage stages: more marks per stage (deterministic layout, no per-frame work).
    for (int i = 0; i < st * 2; ++i) {
        float o = (i % 2 ? 1 : -1) * (3 + i * 2);
        d->drawSegment({c.x + o, c.y - 9}, {c.x - o * 0.4f, c.y + 9}, 0.6f + st * 0.2f, hot);
    }
    p->addChild(d);
}
}
