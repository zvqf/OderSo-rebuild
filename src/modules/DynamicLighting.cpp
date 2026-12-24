#include "DynamicLighting.h"
#include <algorithm>
#include <cmath>
#include <format>
#include "../core/Memory.h"
#include "../sdk/Game.h"

DynamicLighting::DynamicLighting() : Module(0, Category::Category0, XS("Visually adjusts block lighting when holding a block emitting light (e.g. torch)")) {
}

// 0x2b5600
std::string DynamicLighting::getName() {
    return XS("DynamicLighting");
}

// 0x2b57a0
std::string DynamicLighting::getTranslationKey() {
    return XS("mod.dynamic_lighting.name");
}

// 0x2b5d20
void DynamicLighting::onTick() {
    if (!sdk::getLocalPlayer()) return;
    const std::uint8_t light = sdk::backend().mainHand ? static_cast<std::uint8_t>(sdk::backend().mainHand->lightLevel) : 0;   // 0x193e30
    if (light) {
        const Vec3 p = sdk::getPlayerPosition();
        const BlockPos b{static_cast<int>(std::floor(p.x)), static_cast<int>(std::floor(p.y)), static_cast<int>(std::floor(p.z))};
        level = light;
        if (lit && b.x == lastBlock.x && b.y == lastBlock.y && b.z == lastBlock.z && lastLevel == light) return;
        lit = true;
        lastBlock = b;
        lastLevel = light;
    } else {
        if (!lit) return;
        lit = false;
    }
    onDisable();                                           // 0x2b5970
}

// 0x2b5930
void DynamicLighting::onEnable() {
    lastBlock = {0, -500, 0};
}

// 0x2b5960
void DynamicLighting::onDisable() {
    if (!sdk::getLocalPlayer()) return;
    // the 27 chunk sections around the player
    const Vec3 p = sdk::getPlayerPosition();
    const auto section = [](float v) { return static_cast<int>(std::floor(v)) >> 4; };
    for (int dx = -1; dx <= 1; ++dx)
        for (int dy = -1; dy <= 1; ++dy)
            for (int dz = -1; dz <= 1; ++dz) sdk::rebuildChunk({section(p.x) + dx, section(p.y) + dy, section(p.z) + dz});
}
