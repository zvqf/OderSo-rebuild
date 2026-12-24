#include "LowBob.h"
#include <algorithm>
#include <cmath>
#include <format>
#include "../core/Memory.h"
#include "../sdk/Game.h"

LowBob::LowBob() : Module(0, Category::Category0, XS("Removes the slight camera bobbing when view bobbing is enabled")) {
}

// 0x25d590
std::string LowBob::getName() {
    return XS("LowBob");
}

// 0x25d6f0
std::string LowBob::getTranslationKey() {
    return XS("mod.low_bob.name");
}

// 0x25d890
void LowBob::onEnable() {
    const std::uintptr_t at = memory::address(0x25dc90) + 4;
    originalDisplacement = memory::readDisplacement(at);
    value = new (memory::allocateNear(at, sizeof *value)) float(0.0f);                               // 0xb44f0: less than 2 GB from the game
    memory::redirect(at, value);
    if (!sdk::getBoolOption(0x26)) sdk::log(std::format("{}LowBob only has an effect with view bobbing enabled!", XS("§e")));
}

// 0x25dd70
void LowBob::onDisable() {
    memory::patch(memory::address(0x25dc90) + 4, std::span(reinterpret_cast<const std::uint8_t*>(&originalDisplacement), 4));
    memory::releaseNear(value);                                           // 0xb4b00
    value = nullptr;
}

// 0x25de40
std::vector<std::string> LowBob::getAliases() {
    return {XS("minimalviewbobbing")};
}
