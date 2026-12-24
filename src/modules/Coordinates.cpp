#include "Coordinates.h"
#include <algorithm>
#include <cmath>
#include <format>
#include "../core/Memory.h"
#include "../sdk/Game.h"

Coordinates::Coordinates() : TextHudModule(0, Category::Category0, XS("Displays your coordinates")) {
    removeSuffix();
    addBool(XS("Show X"), XS("Shows your X coordinate"), &showX, true);
    addBool(XS("Show Y"), XS("Shows your Y coordinate"), &showY, true);
    addBool(XS("Show Z"), XS("Shows your Z coordinate"), &showZ, true);
    separator.add(XS(","), 0).add(XS(" -"), 1).add(XS(" |"), 2);
    addEnum(XS("Separator"), XS(""), &separator, 0);
    addKeybind(XS("Copy coords"), XS(""), &copyCoords, 0);
    addBool(XS("Decimal"), XS("Shows decimals"), &decimal, true);
    addBool(XS("Show in chat"), XS("Shows coordinates in chat"), &showInChat, false);
}

// 0x3dbea0
std::string Coordinates::getName() {
    return XS("Coordinates");
}

// 0x3dc000
std::string Coordinates::getTranslationKey() {
    return XS("mod.coordinates.name");
}

// 0x3dc190
void Coordinates::initPosition() {
    if (x != -1.0f || y != -1.0f) return;
    x = 2.0f;
    y = 145.0f;
}

// 0x3dc1d0
void Coordinates::render() {
    if (sdk::isKeyDown(copyCoords)) {
        if (!copied && shouldRender() && sdk::getLocalPlayer()) {
            copied = true;
            const Vec3 p = sdk::getPlayerPosition();
            sdk::setClipboard(std::format("{:.2f} {:.2f} {:.2f}", p.x, p.y - 1.62f, p.z));
            sdk::log(std::format("{}Copied coordinates to clipboard!", XS("§a")));
        }
    } else copied = false;
    TextHudModule::render();
}

// 0x3dc950
bool Coordinates::shouldRender() {
    if (showInChat && sdk::screenName() == XS("chat_screen")) return true;
    return HudModule::shouldRender();
}

// 0x3dcbd0
std::string Coordinates::getText() {
    if (!sdk::getLocalPlayer()) return {};
    const Vec3 at = sdk::getPlayerPosition();
    const float v[] = {at.x, at.y - 1.62f, at.z};             // eye height -> feet
    const bool show[] = {showX, showY, showZ};
    const std::string sep = separator.current().name;
    std::string s;
    for (int i = 0; i < 3; ++i) {
        if (!show[i]) continue;
        if (!s.empty()) s += sep + " ";
        if (modTextType.selected == Prefix) { s += "XYZ"[i]; s += ": "; }
        s += decimal ? std::format("{:.2f}", v[i]) : std::format("{:.0f}", v[i]);
    }
    return s.empty() ? s : bracketed(std::move(s));
}
