#include "Biome.h"
#include <algorithm>
#include <cmath>
#include <format>
#include "../core/Memory.h"
#include "../sdk/Game.h"

Biome::Biome() : TextHudModule(0, Category::Category0, XS("Displays the current biome")) {
    removeSuffix();
    addBool(XS("Biome color"), XS("Uses the biome's color as text color"), &biomeColor, true);
}

// 0x4d0f50
std::string Biome::getName() {
    return XS("Biome");
}

// 0x4d10a0
std::string Biome::getTranslationKey() {
    return XS("mod.biome.name");
}

// 0x4d1210
void Biome::initPosition() {
    if (x != -1.0f || y != -1.0f) return;
    x = 2.0f;
    y = 125.0f;
}

// 0x4d1250
void Biome::render() {
    if (!sdk::getLocalPlayer()) return;
    const std::string& biome = sdk::backend().biome;        // 0x1969f0 then 0x193bb0
    if (biome.empty()) return;
    std::string left, right = biome;
    if (modTextType.selected == 1) left = XS("Biome: ");
    if (brackets) { left = "[" + left; right += "§7]"; }
    if (modTextType.selected == 1) left = std::string(brackets ? "[" : "") + XS("Biome: ");
    const Vec2 p = getPosition(x, y), s = getSize();
    const std::string whole = getText();
    const Vec2 at{s.x * 0.5f + p.x - sdk::getTextWidth(whole, size, fontId()) * 0.5f, s.y * 0.5f + p.y - sdk::getTextHeight(size, fontId()) * 0.5f};
    if (background) drawBackground();
    const Vec2 second{at.x + sdk::getTextWidth(left, size, fontId()) + size, at.y};
    const Color text = rainbowText ? rainbow() : textColor;
    sdk::drawText(at, left, text, size, fontId(), shadow);
    sdk::drawText(second, right, biomeColor ? sdk::backend().biomeColor : text, size, fontId(), shadow);
}

// 0x4d1ab0
std::string Biome::getText() {
    if (!sdk::getLocalPlayer() || sdk::backend().biome.empty()) return {};
    const std::string s = (modTextType.selected == Prefix ? "Biome: " : "") + sdk::backend().biome;
    return brackets ? "[" + s + "§7]" : s;                   // color set back to gray before the hook
}
