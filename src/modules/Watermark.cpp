#include "Watermark.h"
#include <algorithm>
#include <cmath>
#include <format>
#include "../core/Memory.h"
#include "../sdk/Game.h"

Watermark::Watermark() : HudModule(0, Category::Category4, XS("Displays the watermark")) {
    font.add(XS("Noto Sans"), 0).add(XS("Mojangles"), 1);
    addEnum(XS("Font"), XS(""), &font, 0);
    addFloat(XS("Size"), XS(""), &size, 1.5f, 0.5f, 2.0f);
}

// 0x175a90
std::string Watermark::getName() {
    return XS("Watermark");
}

// 0x175bf0
std::string Watermark::getTranslationKey() {
    return XS("mod.watermark.name");
}

// 0x175d80
void Watermark::initPosition() {
    if (x != -1.0f || y != -1.0f) return;
    anchor.selected = 3;                                   // the DLL finds the "Anchor" setting by name (0x269d70)
    const Vec2 s = getSize();
    x = s.x + 5.0f;
    y = s.y + 5.0f;
}

// 0x175fe0
void Watermark::render() {
    const Color c = rainbow();
    const Vec2 p = getPosition(x, y), s = getSize();
    sdk::draw::tint({1, 1, 1, 1});
    sdk::draw::centeredText({size * 21.0f + p.x, s.y * 0.5f + p.y}, XS("OderSo"), c, size, font.selected == 1 ? 6 : 7);
    sdk::draw::image(XS("mario/logo"), {p.x, s.y * 0.5f + p.y - size * 10.0f}, {size * 20.0f, size * 20.0f});
}

// 0x1769f0
Vec2 Watermark::getSize() {
    const int f = font.selected == 1 ? 6 : 7;
    return {size * 21.0f + sdk::getTextWidth(XS("OderSo"), size, f), std::max(sdk::getTextHeight(size, f), size * 20.0f)};
}
