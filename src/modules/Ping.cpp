#include "Ping.h"
#include <algorithm>
#include <cmath>
#include <format>
#include "../core/Memory.h"
#include "../sdk/Game.h"

Ping::Ping() : TextHudModule(0, Category::Category0, XS("Displays ping (local = singleplayer world)")) {
    addBool(XS("Dynamic color"), XS("Adjusts the text color based on your ping"), &dynamicColor, true);
    addColor(XS("Low ping color"), XS("Text color when your ping is low (< 65)"), &lowPingColor, Color{0.3333333432674408f, 1.0f, 0.3333333432674408f, -1.0f}, [this] { return dynamicColor; });
    addColor(XS("Medium ping color"), XS("Text color when your ping is medium (>= 65)"), &mediumPingColor, Color{1.0f, 1.0f, 0.3333333432674408f, -1.0f}, [this] { return dynamicColor; });
    addColor(XS("High ping color"), XS("Text color when your ping is high (>= 120)"), &highPingColor, Color{1.0f, 0.3333333432674408f, 0.3333333432674408f, -1.0f}, [this] { return dynamicColor; });
    addColor(XS("Very high ping color"), XS("Text color when your ping is very high (>= 250)"), &veryHighPingColor, Color{0.6666666865348816f, 0.0f, 0.0f, -1.0f}, [this] { return dynamicColor; });
}

// 0x29e4b0
std::string Ping::getName() {
    return XS("Ping");
}

// 0x29e5f0
std::string Ping::getTranslationKey() {
    return XS("mod.ping.name");
}

// 0x1e52c0
void Ping::initPosition() {
    if (x != -1.0f || y != -1.0f) return;
    x = 2.0f;
    y = 85.0f;
}

// 0x29e760
void Ping::render() {
    if (!sdk::getLocalPlayer()) return;
    const Vec2 p = getPosition(x, y), s = getSize();
    const std::string whole = getText();
    Vec2 at{s.x * 0.5f + p.x - sdk::getTextWidth(whole, size, fontId()) * 0.5f, s.y * 0.5f + p.y - sdk::getTextHeight(size, fontId()) * 0.5f};
    if (background) drawBackground();
    const Color base = rainbowText ? rainbow() : textColor;
    const int ping = sdk::backend().ping;
    const bool local = sdk::backend().localWorld;
    Color value = base;
    if (!local && dynamicColor)
        value = ping < 65 ? lowPingColor : ping < 120 ? mediumPingColor : ping < 250 ? highPingColor : veryHighPingColor;
    const std::string text = local ? XS("Local") : modTextType.selected == 2 ? std::format("{} ms", ping) : std::to_string(ping);
    const std::string prefix = !local && modTextType.selected == 1 ? XS("Ping: ") : "";
    const auto width = [&](const std::string& t) { return sdk::getTextWidth(t, size, fontId()); };
    if (brackets) {
        const float w = width("[");
        sdk::drawText(at, "[", base, size, fontId(), shadow);
        sdk::drawText({at.x + w + width(prefix + text), at.y}, "]", base, size, fontId(), shadow);
        at.x += w;
    }
    if (!prefix.empty()) {
        sdk::drawText(at, prefix, base, size, fontId(), shadow);
        at.x += width(prefix);
    }
    sdk::drawText(at, text, value, size, fontId(), shadow);
}

// 0x29fd40
std::string Ping::getText() {
    if (sdk::backend().localWorld) return bracketed(XS("Local"));
    const int v = sdk::backend().ping;
    switch (modTextType.selected) {
        case Prefix: return bracketed(std::format("Ping: {}", v));
        case Suffix: return bracketed(std::format("{} ms", v));
        default: return bracketed(std::to_string(v));
    }
}
