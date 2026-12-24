#include "EffectDisplay.h"
#include <algorithm>
#include <cmath>
#include <format>
#include "../core/Memory.h"
#include "../sdk/Game.h"

EffectDisplay::EffectDisplay() : HudModule(0, Category::Category0, XS("Displays your current effects")) {
    font.add(XS("Noto Sans"), 0).add(XS("Mojangles"), 1);
    addEnum(XS("Font"), XS(""), &font, 0);
    addFloat(XS("Size"), XS(""), &size, 1.0f, 0.5f, 2.0f);
    textDisplayed.add(XS("Name & Level"), 0).add(XS("Duration"), 1).add(XS("Both"), 2);
    addEnum(XS("Text displayed"), XS("What text should be shown next to the effect's icon"), &textDisplayed, 2);
}

// 0x2b7340
std::string EffectDisplay::getName() {
    return XS("EffectDisplay");
}

// 0x2b74b0
std::string EffectDisplay::getTranslationKey() {
    return XS("mod.effect_display.name");
}

// 0x2b7640
std::vector<std::string> EffectDisplay::getAliases() {
    return {XS("potionhud")};
}

// 0x2b7850
void EffectDisplay::initPosition() {
    if (x != -1.0f || y != -1.0f) return;
    x = 29.0f;
    y = 58.0f;
    anchor.selected = 1;
}

// 0x2b7a90
void EffectDisplay::render() {
    if (!sdk::getLocalPlayer()) return;
    const Vec2 total = getSize();
    const float side = size * 24.0f;
    float widest = side, height = 0;
    int row = 0;
    for (const sdk::Effect& e : sdk::backend().effects) {
        if (e.id == 0 || e.name.empty()) continue;
        const Vec2 at = getPosition(x, y);
        const float y = float(row) * side + at.y;
        std::string duration = XS("infinite");
        if (e.duration != -1) duration = std::format("{:02d}:{:02d}", e.duration / 1200, e.duration / 20 % 60);
        static constexpr const char* roman[] = {"I", "II", "III", "IV", "V", "VI"};
        std::string name;                                       // "night_vision" becomes "Night Vision"
        bool first = true;
        for (char c : e.name) {
            if (c == '_') { name += ' '; first = true; continue; }
            name += first ? char(std::toupper(static_cast<unsigned char>(c))) : c;
            first = false;
        }
        name += ' ' + (e.amplifier >= 0 && e.amplifier < 6 ? std::string(roman[e.amplifier]) : std::to_string(e.amplifier + 1));
        const int f = font.selected == 1 ? 6 : 7;
        const float durationWidth = sdk::getTextWidth(duration, size, f), nameWidth = sdk::getTextWidth(name, size, f);
        const bool right = anchor.selected & 1;
        if (e.id != 0x17) {                                     // saturation has no icon
            // blinks during the last ten seconds
            const float alpha = e.duration != -1 && e.duration < 201 ? float(std::abs(e.duration % 10 - 5)) * 0.12f + 0.4f : -1.0f;
            icon(right ? total.x + at.x - side : at.x, y, side, XS("textures/ui/") + e.name + XS("_effect"), alpha);
        }
        const auto textX = [&](float width) { return right ? at.x + total.x - side - (size + size) - width : size + size + side + at.x; };
        const float middle = side * 0.5f + y, textHeight = sdk::getTextHeight(size, f);
        const int shown = textDisplayed.selected;
        if (shown != 0) sdk::drawText({textX(durationWidth), middle + (shown == 1 ? textHeight * -0.5f : size)}, duration, {1, 1, 1, 1}, size, f, true);
        if (shown != 1) sdk::drawText({textX(nameWidth), shown == 0 ? middle + textHeight * -0.5f : middle - textHeight - size}, name, {1, 1, 1, 1}, size, f, true);
        widest = std::max(widest, size + size + std::max(nameWidth, durationWidth) + side);
        height += side;
        ++row;
    }
    lastSize = {widest, height};
}

// 0x2bae70
void EffectDisplay::renderInEditor(bool selected) {
    if (!sdk::getLocalPlayer()) return;
    const auto& effects = sdk::backend().effects;
    if (std::any_of(effects.begin(), effects.end(), [](const sdk::Effect& e) { return e.id != 0; })) render();
    else {                                                      // no effect: an example
        const float side = size * 24.0f;
        lastSize = {side, side};
        const Vec2 at = getPosition(x, y);
        sdk::draw::begin(sdk::draw::Quads);
        sdk::draw::vertexUV(at.x, at.y, 0, 0, 0);
        sdk::draw::vertexUV(at.x, at.y + side, 0, 0, 1);
        sdk::draw::vertexUV(at.x + side, at.y + side, 0, 1, 1);
        sdk::draw::vertexUV(at.x + side, at.y, 0, 1, 0);
        sdk::draw::endTextured(XS("textures/ui/haste_effect"));
    }
    if (selected) drawEditorOverlay();
}

// 0x2bb880
Vec2 EffectDisplay::getSize() {
    const float min = size * 24.0f;
    if (!sdk::getLocalPlayer()) return {min, min};
    return {std::max(min, lastSize.x), std::max(min, lastSize.y)};
}

// 0x2bb800
bool EffectDisplay::shouldRender() {
    return HudModule::shouldRender() && sdk::backend().hudElementVisible[11];   // "effects" element of /hud
}

void EffectDisplay::icon(float x, float y, float side, const std::string& texture, float alpha) {
    sdk::draw::begin(sdk::draw::Triangles);
    if (alpha >= 0) sdk::draw::colorRGBA(1, 1, 1, alpha);
    sdk::draw::vertexUV(x, y, 0, 0, 0);
    sdk::draw::vertexUV(x, y + side, 0, 0, 1);
    sdk::draw::vertexUV(x + side, y, 0, 1, 0);
    sdk::draw::vertexUV(x, y + side, 0, 0, 1);
    sdk::draw::vertexUV(x + side, y + side, 0, 1, 1);
    sdk::draw::vertexUV(x + side, y, 0, 1, 0);
    sdk::draw::endTextured(texture);
}
