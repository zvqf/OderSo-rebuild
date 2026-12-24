#include "Position.h"
#include <algorithm>
#include <cmath>
#include <format>
#include "../core/Memory.h"
#include "../sdk/Game.h"

Position::Position() : HudModule(0, Category::Category0, XS("Modifies the position text")) {
    addBool(XS("Disable"), XS("Disables the position text from being rendered"), &disable_, false);
    addBool(XS("No background"), XS("Removes the background from the position text"), &noBackground, false, [this] { return !disable_; });
    addBool(XS("Move"), XS("Makes the position text movable"), &move, true, [this] { return !disable_; });
}

// 0x1a3fd0
std::string Position::getName() {
    return XS("Position");
}

// 0x1a4120
std::string Position::getTranslationKey() {
    return XS("mod.position.name");
}

// 0x1a42b0
void Position::onDisable() {
    if (moved && sdk::getLocalPlayer() && control) {
        sdk::setControlPosition(*control, originalPosition);
    }
    found = moved = false;
    control = nullptr;
}

// 0x1a4450
void Position::onFrame() {
    VanillaElement e = element();
    if (e.acquire(XS("player_position"))) followVanilla(e, move);
}

// 0x1a4430
void Position::vf16(void* ctx) {
    found = moved = false;
    control = nullptr;
}

// 0x1a5100
void Position::renderInEditor(bool selected) {
    drawEditorLabel(XS("Position"), elementSize, selected);
}

// 0x1a56f0
Vec2 Position::getSize() {
    return labelSize(XS("Position"), elementSize);
}

HudModule::VanillaElement Position::element() {
    return {found, moved, wasMoving, control, originalPosition, elementSize, lastPosition};
}
