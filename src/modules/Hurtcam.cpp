#include "Hurtcam.h"
#include <algorithm>
#include <cmath>
#include <format>
#include "../core/Memory.h"
#include "../sdk/Game.h"

Hurtcam::Hurtcam() : Module(0, Category::Category0, XS("Modifies hurt cam rotation behavior")) {
    addBool(XS("Disable"), XS("Disables the hurt cam entirely"), &disable_, true);
    addFloat(XS("Multiplier"), XS("Rotation multiplier"), &multiplier, 1.0f, 0.0f, 10.0f, [this] { return !disable_; });
    addBool(XS("Invert"), XS("Inverts rotation"), &invert, false, [this] { return !disable_; });
}

// 0x36b880
std::string Hurtcam::getName() {
    return XS("Hurtcam");
}

// 0x36b9d0
std::string Hurtcam::getTranslationKey() {
    return XS("mod.hurtcam.name");
}

// 0x36be30
void Hurtcam::onTick() {
    if (lastMultiplier == multiplier && lastDisable == disable_ && lastInvert == invert) return;
    lastMultiplier = multiplier;
    lastDisable = disable_;
    lastInvert = invert;
    const float v = multiplier * gameMultiplier;
    if (value) *value = disable_ ? 0.0f : invert ? -v : v;
}

// 0x36bb70
void Hurtcam::onEnable() {
    lastMultiplier = -1.0f;
    lastDisable = lastInvert = false;
    originalDisplacement = memory::readDisplacement(memory::address(0x36bc80) + 4);
    value = new (memory::allocateNear(memory::address(0x36bc80), sizeof *value)) float(0.0f);
    memory::redirect(memory::address(0x36bc80) + 4, value);
}

// 0x36bd60
void Hurtcam::onDisable() {
    memory::patch(memory::address(0x36bc80) + 4, std::span(reinterpret_cast<const std::uint8_t*>(&originalDisplacement), 4));
    memory::releaseNear(value);                                           // 0xb4b00
    value = nullptr;
}

// 0x36bec0
std::vector<std::string> Hurtcam::getAliases() {
    return {XS("nohurtcam")};
}
