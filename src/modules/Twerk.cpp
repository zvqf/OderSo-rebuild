#include "Twerk.h"
#include <algorithm>
#include <cmath>
#include <format>
#include "../core/Memory.h"
#include "../sdk/Game.h"

Twerk::Twerk() : Module(0, Category::Category1, XS("Crouch Spam.")) {
    addInt(XS("Delay"), XS(""), &delay, 10, 1, 100);
}

// 0x223b60
std::string Twerk::getName() {
    return XS("Twerk");
}

// 0x223cb0
std::string Twerk::getTranslationKey() {
    return XS("mod.twerk.name");
}

// 0x223f80
void Twerk::onTick() {
    if (++tick < delay) return;
    if (sdk::getLocalPlayer()) sdk::moveFlags() ^= sdk::MoveSneak;
    tick = 0;
}

// 0x223e20
void Twerk::onDisable() {
    if (!sdk::getLocalPlayer()) return;
    sdk::moveFlags() &= ~sdk::MoveSneak;
}
