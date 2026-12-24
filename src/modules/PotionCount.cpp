#include "PotionCount.h"
#include <algorithm>
#include <cmath>
#include <format>
#include "../core/Memory.h"
#include "../sdk/Game.h"

PotionCount::PotionCount() : TextHudModule(0, Category::Category0, XS("Displays the amount of potions in your inventory")) {
    addBool(XS("Show item"), XS("Shows a potion next to the text"), &showItem, true);
}

// 0x1aaf70
std::string PotionCount::getName() {
    return XS("PotionCount");
}

// 0x1ab0d0
std::string PotionCount::getTranslationKey() {
    return XS("mod.potion_count.name");
}

// 0x1ab260
void PotionCount::onTick() {
    if (!sdk::getLocalPlayer()) return;
    if (tick++ < 1) return;                                 // every other tick
    count = 0;
    tick = 0;
    const auto& inventory = sdk::backend().inventory;       // 36 slots
    for (const auto& stack : inventory)
        if (stack && stack->name.find(XS("potion")) != std::string::npos) count += stack->count;
}

// 0x1ab630
void PotionCount::initPosition() {
    if (x != -1.0f || y != -1.0f) return;
    x = 2.0f;
    y = 175.0f;
}

// 0x1ab670
void PotionCount::render() {
    if (!sdk::getLocalPlayer()) return;
    const std::string text = getText();
    const float w = sdk::getTextWidth(text, size, fontId()), h = sdk::getTextHeight(size, fontId());
    const float icon = showItem ? size + size + h : 0.0f;
    const Vec2 p = getPosition(x, y), s = getSize();
    if (background) drawBackground();
    Vec2 at{s.x * 0.5f + p.x - (icon + w) * 0.5f, s.y * 0.5f + p.y - h * 0.5f};
    if (showItem) {
        Vec2 item = at;
        if (anchor.selected & 1) item.x = size + size + w + at.x;   // on the right side of the screen: the item goes after the text
        else at.x = size + size + h + at.x;
        sdk::draw::item(XS("minecraft:potion"), item, h * 0.0625f);
    }
    sdk::drawText(at, text, rainbowText ? rainbow() : textColor, size, fontId(), shadow);
}

// 0x1ad5d0
Vec2 PotionCount::getSize() {
    Vec2 s = TextHudModule::getSize();
    if (showItem) s.x += size + size + sdk::getTextHeight(size, fontId());
    return s;
}

// 0x1ace10
std::string PotionCount::getText() {
    std::string s;
    switch (modTextType.selected) {
        case Prefix: s = std::format("Potions: {}", count); break;
        case Suffix: s = std::format("{} potions", count); break;
        default: s = std::format("{}", count); break;
    }
    return bracketed(std::move(s));
}
