#include "ReachDisplay.h"
#include <algorithm>
#include <cmath>
#include <format>
#include "../core/Memory.h"
#include "../sdk/Game.h"

ReachDisplay::ReachDisplay() : TextHudModule(0, Category::Category2, XS("Displays your reach.")) {
}

// 0x1ad9b0
std::string ReachDisplay::getName() {
    return XS("ReachDisplay");
}

// 0x1adb10
std::string ReachDisplay::getTranslationKey() {
    return XS("mod.reach_display.name");
}

// 0x1adcb0
void ReachDisplay::onTick() {
    if (!sdk::getLocalPlayer()) return;
    if (reach > 0.0f && ticksSinceHit++ > 0x4E) reach = 0.0f;
}

// 0x1adca0
void ReachDisplay::onEnable() {
    reach = 0.0f;
    ticksSinceHit = 0;
}

// 0x1add70
void ReachDisplay::onAttack(void* target) {
    const sdk::HitResult& h = sdk::backend().hit;
    if (h.type != 1) return;
    ticksSinceHit = 0;
    const float dx = h.from.x - h.to.x, dy = h.from.y - h.to.y, dz = h.from.z - h.to.z;
    reach = std::sqrt(dz * dz + dx * dx + dy * dy);
}

// 0x1ade60
void ReachDisplay::initPosition() {
    if (x != -1.0f || y != -1.0f) return;
    x = 2.0f;
    y = 11.5f;
    anchor.selected = 2;
}

// 0x1ae0a0
std::string ReachDisplay::getText() {
    std::string s;
    switch (modTextType.selected) {
        case Prefix: s = std::format("Reach: {:.2f}", reach); break;
        case Suffix: s = std::format("{:.2f} reach", reach); break;
        default: s = std::format("{:.2f}", reach); break;
    }
    return bracketed(std::move(s));
}
