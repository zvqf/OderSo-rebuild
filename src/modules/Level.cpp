#include "Level.h"
#include <algorithm>
#include <cmath>
#include <format>
#include "../core/Memory.h"
#include "../sdk/Game.h"

Level::Level() : TextHudModule(0, Category::Category0, XS("Shows you the percentage of the experience bar")) {
    removeSuffix();
}

// 0x378d10
std::string Level::getName() {
    return XS("Level");
}

// 0x378e60
std::string Level::getTranslationKey() {
    return XS("mod.level.name");
}

// 0x378fd0
void Level::initPosition() {
    if (x != -1.0f || y != -1.0f) return;
    x = 2.0f;
    y = 135.0f;
}

// 0x379010
std::string Level::getText() {
    if (!sdk::getLocalPlayer()) return {};
    const float xp = sdk::backend().experience;
    const int mode = sdk::backend().gameMode;
    // experience only exists in survival (0) and adventure (2)
    if (xp < 0 || (mode != 0 && mode != 2)) return bracketed(XS("No level available"));
    return bracketed(modTextType.selected == Prefix ? std::format("Level: {:.2f}%", xp * 100.0f) : std::format("{:.2f}%", xp * 100.0f));
}
