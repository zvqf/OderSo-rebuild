#include "LowFire.h"
#include <algorithm>
#include <cmath>
#include <format>
#include "../core/Memory.h"
#include "../sdk/Game.h"

LowFire::LowFire() : Module(0, Category::Category0, XS("Lowers the fire overlay")) {
    addBool(XS("NoFire"), XS("Disables the overlay entirely"), &nofire, false);
    addFloat(XS("Height"), XS("Height modifier for the overlay"), &height, 0.800000011920929f, 0.0f, 1.5f, [this] { return !nofire; });
}

// 0x25ee00
std::string LowFire::getName() {
    return XS("LowFire");
}

// 0x25ef50
std::string LowFire::getTranslationKey() {
    return XS("mod.low_fire.name");
}

// 0x25f8c0
void LowFire::onTick() {
    if (nofire == removed()) return;
    if (nofire) memory::nop(memory::address(0x25f710), 5);
    else memory::patch(memory::address(0x25f710), saved());
    removed() = nofire;
}

// 0x25f2c0
void LowFire::onEnable() {
    // The DLL hooks fire rendering here (0x25f520 -> 0x25f0e0) to apply "height". No hook in this version.
    memory::backup(memory::address(0x25f710), saved());
}

// 0x25f7f0
void LowFire::onDisable() {
    memory::patch(memory::address(0x25f710), saved());   // and hook removal
}

std::array<std::uint8_t, 5>& LowFire::saved() {
    static std::array<std::uint8_t, 5> b{};
    return b;
}

bool& LowFire::removed() {
    static bool b = false;
    return b;
}
