#include "AutoJump.h"
#include <algorithm>
#include <cmath>
#include <format>
#include "../core/Memory.h"
#include "../sdk/Game.h"

AutoJump::AutoJump() : Module(0, Category::Category1, XS("Automatically jumps")) {
}

// 0x4c1380
std::string AutoJump::getName() {
    return XS("AutoJump");
}

// 0x4c14d0
std::string AutoJump::getTranslationKey() {
    return XS("mod.auto_jump.name");
}

// 0x4c1660
void AutoJump::onTick() {
    if (!sdk::getLocalPlayer()) return;
    sdk::moveFlags() |= sdk::MoveJump;
}

// 0x4c1700
void AutoJump::onDisable() {
    if (!sdk::getLocalPlayer()) return;
    sdk::moveFlags() &= ~sdk::MoveJump;
}
