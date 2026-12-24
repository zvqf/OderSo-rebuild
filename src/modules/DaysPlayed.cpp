#include "DaysPlayed.h"
#include <algorithm>
#include <cmath>
#include <format>
#include "../core/Memory.h"
#include "../sdk/Game.h"

DaysPlayed::DaysPlayed() : HudModule(0, Category::Category0, XS("Modifies the days played text")) {
    addBool(XS("Disable"), XS("Disables the position text from being rendered"), &disable_, false);
    addBool(XS("No background"), XS("Removes the background from the position text"), &noBackground, false, [this] { return !disable_; });
    addBool(XS("Move"), XS("Makes the days played text movable"), &move, true, [this] { return !disable_; });
}

// 0x3f2b80
std::string DaysPlayed::getName() {
    return XS("DaysPlayed");
}

// 0x3f2cf0
std::string DaysPlayed::getTranslationKey() {
    return XS("mod.days_played.name");
}

// 0x1a42b0
void DaysPlayed::onDisable() {
    if (moved && sdk::getLocalPlayer() && control) {
        sdk::setControlPosition(*control, originalPosition);
    }
    found = moved = false;
    control = nullptr;
}

// 0x3f2e80
void DaysPlayed::onFrame() {
    VanillaElement e = element();
    if (e.acquire(XS("number_of_days_played"))) followVanilla(e, move);
}

// 0x1a4430
void DaysPlayed::vf16(void* ctx) {
    found = moved = false;
    control = nullptr;
}

// 0x3f3ac0
void DaysPlayed::renderInEditor(bool selected) {
    drawEditorLabel(XS("DaysPlayed"), elementSize, selected);
}

// 0x3f3e30
Vec2 DaysPlayed::getSize() {
    return labelSize(XS("DaysPlayed"), elementSize);
}

HudModule::VanillaElement DaysPlayed::element() {
    return {found, moved, wasMoving, control, originalPosition, elementSize, lastPosition};
}
