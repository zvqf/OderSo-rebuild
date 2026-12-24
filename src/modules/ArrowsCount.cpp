#include "ArrowsCount.h"
#include <algorithm>
#include <cmath>
#include <format>
#include "../core/Memory.h"
#include "../sdk/Game.h"

ArrowsCount::ArrowsCount() : TextHudModule(0, Category::Category0, XS("Displays the amount of arrows in your inventory")) {
    addBool(XS("Show item"), XS("Shows an arrow next to the text"), &showItem, true);
}

// 0x4bed90
std::string ArrowsCount::getName() {
    return XS("ArrowsCount");
}

// 0x4beef0
std::string ArrowsCount::getTranslationKey() {
    return XS("mod.arrows_count.name");
}

// 0x4bf080
void ArrowsCount::onTick() {
    if (!sdk::getLocalPlayer()) return;
    if (tick++ < 1) return;                                 // every other tick
    count = 0;
    tick = 0;
    const auto& inventory = sdk::backend().inventory;       // 36 slots
    for (const auto& stack : inventory)
        if (stack && stack->name.find(XS("arrow")) != std::string::npos) count += stack->count;
    const auto& off = sdk::backend().offhand;
    if (off && off->name.find(XS("arrow")) != std::string::npos) count += off->count;
}

// 0x4bf660
std::vector<std::string> ArrowsCount::getAliases() {
    return {XS("arrowcounter")};
}

// 0x4bf870
void ArrowsCount::initPosition() {
    if (x != -1.0f || y != -1.0f) return;
    x = 2.0f;
    y = 115.0f;
}

// 0x4bf8b0
void ArrowsCount::render() {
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
        sdk::draw::item(XS("minecraft:arrow"), item, h * 0.0625f);
    }
    sdk::drawText(at, text, rainbowText ? rainbow() : textColor, size, fontId(), shadow);
}

// 0x4c1100
Vec2 ArrowsCount::getSize() {
    Vec2 s = TextHudModule::getSize();
    if (showItem) s.x += size + size + sdk::getTextHeight(size, fontId());
    return s;
}

// 0x4c09f0
std::string ArrowsCount::getText() {
    std::string s;
    switch (modTextType.selected) {
        case Prefix: s = std::format("Arrows: {}", count); break;
        case Suffix: s = std::format("{} arrows", count); break;
        default: s = std::format("{}", count); break;
    }
    return bracketed(std::move(s));
}
