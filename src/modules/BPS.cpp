#include "BPS.h"
#include <algorithm>
#include <cmath>
#include <format>
#include "../core/Memory.h"
#include "../sdk/Game.h"

BPS::BPS() : TextHudModule(0, Category::Category0, XS("Displays the blocks per second you are travelling at")) {
}

// 0x4c1a10
std::string BPS::getName() {
    return XS("BPS");
}

// 0x4c1b50
std::string BPS::getTranslationKey() {
    return XS("mod.bps.name");
}

// 0x4c1cb0
std::vector<std::string> BPS::getAliases() {
    return {XS("speeddisplay")};
}

// 0x4c1ec0
void BPS::initPosition() {
    if (x != -1.0f || y != -1.0f) return;
    x = 2.0f;
    y = 105.0f;
}

// 0x4c1f00
std::string BPS::getText() {
    if (!sdk::getLocalPlayer()) return {};
    const float v = sdk::backend().playerSpeed;
    switch (modTextType.selected) {
        case Prefix: return bracketed(std::format("BPS: {:.2f}", v));
        case Suffix: return bracketed(std::format("{:.2f} BPS", v));
        default: return bracketed(std::format("{:.2f}", v));
    }
}
