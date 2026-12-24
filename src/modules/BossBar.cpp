#include "BossBar.h"
#include <algorithm>
#include <cmath>
#include <format>
#include "../core/Memory.h"
#include "../sdk/Game.h"

BossBar::BossBar() : HudModule(0, Category::Category0, XS("Modifies the boss bar")) {
    addBool(XS("Disable"), XS("Disables the boss bar"), &disable_, false);
    addBool(XS("Move"), XS("Makes the boss bar movable"), &move, true, [this] { return !disable_; });
}

// 0x38ba70
std::string BossBar::getName() {
    return XS("BossBar");
}

// 0x38bbc0
std::string BossBar::getTranslationKey() {
    return XS("mod.boss_bar.name");
}

// 0x1a42b0
void BossBar::onDisable() {
    if (moved && sdk::getLocalPlayer() && control) {
        sdk::setControlPosition(*control, originalPosition);
    }
    found = moved = false;
    control = nullptr;
}

// 0x38bd50
void BossBar::onFrame() {
    VanillaElement e = element();
    if (e.acquire(XS("boss_health_grid"))) followVanilla(e, move);
}

// 0x1a4430
void BossBar::vf16(void* ctx) {
    found = moved = false;
    control = nullptr;
}

// 0x38c9b0
void BossBar::renderInEditor(bool selected) {
    drawEditorLabel(XS("BossBar"), elementSize, selected);
}

// 0x38ccf0
Vec2 BossBar::getSize() {
    return labelSize(XS("BossBar"), elementSize);
}

HudModule::VanillaElement BossBar::element() {
    return {found, moved, wasMoving, control, originalPosition, elementSize, lastPosition};
}
