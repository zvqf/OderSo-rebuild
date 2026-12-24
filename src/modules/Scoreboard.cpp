#include "Scoreboard.h"
#include <algorithm>
#include <cmath>
#include <format>
#include "../core/Memory.h"
#include "../sdk/Game.h"

Scoreboard::Scoreboard() : HudModule(0, Category::Category0, XS("Modifies the scoreboard")) {
    addBool(XS("Disable"), XS("Disables the scoreboard from being rendered"), &disable_, false);
    addBool(XS("No background"), XS("Removes the background from the scoreboard"), &noBackground, false, [this] { return !disable_; });
    addBool(XS("No numbers"), XS("Removes the numbers from the scoreboard"), &noNumbers, false, [this] { return !disable_; });
    addBool(XS("Move"), XS("Makes the scoreboard movable"), &move, true, [this] { return !disable_; });
}

// 0x1e0ec0
std::string Scoreboard::getName() {
    return XS("Scoreboard");
}

// 0x1e1030
std::string Scoreboard::getTranslationKey() {
    return XS("mod.scoreboard.name");
}

// 0x1e11c0
void Scoreboard::onDisable() {
    if (moved && sdk::getLocalPlayer() && control) {
        sdk::setControlPosition(*control, originalPosition);
    }
    found = moved = false;
    control = nullptr;
}

// 0x1e1340
void Scoreboard::onFrame() {
    VanillaElement e = element();
    // The list of lines (0xE0) and scores (0xF0) is read once here; it is only used by the display hooks.
    e.recheck = true;
    e.onFound = [this] { sdk::visitControl(*control); };
    if (e.acquire(sdk::backend().onHive ? XS("hive_scoreboard_entry_final") : XS("sidebar"))) followVanilla(e, move);
}

// 0x1a4430
void Scoreboard::vf16(void* ctx) {
    found = moved = false;
    control = nullptr;
}

// 0x1e21b0
void Scoreboard::renderInEditor(bool selected) {
    drawEditorLabel(XS("Scoreboard"), elementSize, selected);
}

// 0x1e2530
Vec2 Scoreboard::getSize() {
    return labelSize(XS("Scoreboard"), elementSize);
}

HudModule::VanillaElement Scoreboard::element() {
    return {found, moved, wasMoving, control, originalPosition, elementSize, lastPosition};
}
