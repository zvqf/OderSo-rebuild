#include "PaperDoll.h"
#include <algorithm>
#include <cmath>
#include <format>
#include "../core/Memory.h"
#include "../sdk/Game.h"

PaperDoll::PaperDoll() : HudModule(0, Category::Category0, XS("Modifies the paper doll")) {
    addBool(XS("Disable"), XS("Disables the paper doll"), &disable_, false);
    addBool(XS("Always show"), XS("Always shows the paper doll"), &alwaysShow, false, [this] { return !disable_; });
    addFloat(XS("Scale"), XS("Scales the paper doll"), &scale, 1.0f, 0.10000000149011612f, 5.0f, [this] { return !disable_; });
    addBool(XS("Move"), XS("Makes the paper doll movable"), &move, true, [this] { return !disable_; });
}

// 0x2933a0
std::string PaperDoll::getName() {
    return XS("PaperDoll");
}

// 0x293500
std::string PaperDoll::getTranslationKey() {
    return XS("mod.paper_doll.name");
}

// 0x293690
void PaperDoll::onDisable() {
    if (moved && sdk::getLocalPlayer() && control) {
        control->position = originalPosition;
        control->size = {15.0f, 15.0f};
    }
    found = moved = false;
    control = nullptr;
}

// 0x2937b0
void PaperDoll::onFrame() {
    VanillaElement e = element();
    if (!e.acquire(XS("hud_player"))) return;
    // Same logic as the other elements, without a new layout pass.
    if (move != wasMoving && found) {
        wasMoving = move;
        control->position = move ? getPosition(x, y) : originalPosition;
        moved = move;
    }
    control->size = {scale * 15.0f, scale * 15.0f};
    if (alwaysShow) control->alpha = 1.0f;                 // 5th component of the control
    if (!(moved && found)) {
        if (x == -1.0f && y == -1.0f) { x = control->position.x; y = control->position.y; }
        if (!found) { originalPosition = control->position; elementSize = control->size; found = true; }
        if (!moved) { lastPosition = getPosition(x, y); moved = true; }
    }
    elementSize = control->size;
    if (move) control->position = getPosition(x, y);
}

// 0x293790
void PaperDoll::vf16(void* ctx) {
    found = moved = false;
    control = nullptr;
}

// 0x294290
void PaperDoll::renderInEditor(bool selected) {
    drawEditorLabel(XS("PaperDoll"), elementSize, selected);
}

// 0x2945e0
Vec2 PaperDoll::getSize() {
    return labelSize(XS("PaperDoll"), elementSize);
}

HudModule::VanillaElement PaperDoll::element() {
    return {found, moved, wasMoving, control, originalPosition, elementSize, lastPosition};
}
