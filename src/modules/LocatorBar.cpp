#include "LocatorBar.h"
#include <algorithm>
#include <cmath>
#include <format>
#include "../core/Memory.h"
#include "../sdk/Game.h"
#include <algorithm>
#include <cmath>
#include "../core/ModuleManager.h"
#include "Waypoints.h"

LocatorBar::LocatorBar() : Module(0, Category::Category0, XS("Various modifications for the locator bar")) {
    addBool(XS("Render heads"), XS("Shows player heads instead of dots"), &renderHeads, true);
    addFloat(XS("Head size"), XS(""), &headSize, 1.0f, 0.5f, 1.5f, [this] { return renderHeads; });
    addBool(XS("Distance scaling"), XS("Makes heads of far away players smaller"), &distanceScaling, true, [this] { return renderHeads; });
    border.add(XS("None"), 0).add(XS("Player color"), 1).add(XS("Static color"), 2);
    addEnum(XS("Border"), XS("Draws a border around the heads and colors the names"), &border, 0, [this] { return renderHeads; });
    addInt(XS("Border thickness"), XS(""), &borderThickness, 2, 2, 4, [this] { return renderHeads && border.selected != 0; });
    addColor(XS("Border color"), XS(""), &borderColor, Color{1.0f, 1.0f, 1.0f, -1.0f}, [this] { return renderHeads && border.selected == 2; });
    playerNames.add(XS("Never"), 0).add(XS("Always"), 1).add(XS("Looking at"), 2).add(XS("Player list"), 3);
    addEnum(XS("Player names"), XS("When names are shown above players on the locator bar"), &playerNames, 2);
    playerFilter.add(XS("All players"), 0).add(XS("Include only"), 1).add(XS("Exclude only"), 2);
    addEnum(XS("Player filter"), XS("Which players are shown on the locator bar, edit the list with .locatorbar"), &playerFilter, 0);
    addBool(XS("Only nearby players"), XS("Hides players that are not loaded around you"), &onlyNearbyPlayers, false);
    addBool(XS("Show waypoints"), XS("Shows the first letter of your waypoints on the locator bar"), &showWaypoints, true);
    waypointNames.add(XS("Never"), 0).add(XS("Always"), 1).add(XS("Looking at"), 2);
    addEnum(XS("Waypoint names"), XS("When names are shown above waypoints on the locator bar"), &waypointNames, 2, [this] { return showWaypoints; });
    addBool(XS("Compass"), XS("Shows the cardinal directions on the locator bar"), &compass, true);
    addColor(XS("Compass color"), XS(""), &compassColor, Color{1.0f, 1.0f, 1.0f, -1.0f}, [this] { return compass; });
    addBool(XS("Compass outline"), XS("Draws an outline around the compass letters"), &compassOutline, true, [this] { return compass; });
    addColor(XS("Outline color"), XS(""), &outlineColor, Color{0.0f, 0.0f, 0.0f, -1.0f}, [this] { return compass && compassOutline; });
    addBool(XS("Coordinates notation"), XS("Shows +Z, -X, -Z and +X instead of S, W, N and E"), &coordinatesNotation, false, [this] { return compass; });
    addBool(XS("Show XP bar"), XS("Shows the XP bar behind the locator bar"), &showXPBar, false);
}

// 0x251ae0
std::string LocatorBar::getName() {
    return XS("LocatorBar");
}

// 0x251c50
std::string LocatorBar::getTranslationKey() {
    return XS("mod.locator_bar.name");
}

// 0x255820
void LocatorBar::onFrame() {
    waypointLabels.clear();
    if (!sdk::getLocalPlayer() || sdk::screenName() != "hud_screen" || sdk::clockMillis() - drawnAt > 100) {      // the game's bar is no longer drawn
        labels.clear();
        return;
    }
    if (compass) drawCompass();
    if (showWaypoints) drawWaypoints();
    drawLabels();
}

// 0x258180
void LocatorBar::loadConfig(const Json& json) {
    Module::loadConfig(json);
    players.clear();
    const std::string name = getDisplayName();
    if (!json.contains(name) || !json.at(name).contains(XS("players")) || !json.at(name).at(XS("players")).isArray()) return;
    for (const Json& n : json.at(name).at(XS("players")).array())
        if (n.isString()) players.push_back(n.string());
}

// 0x25bb00
void LocatorBar::saveConfig(Json& json) {
    Module::saveConfig(json);
    Json::Array list;
    for (const std::string& n : players) list.push_back(n);
    json[getDisplayName()][XS("players")] = list;
}

float LocatorBar::place(float angle) const {
    // difference with the look direction, brought back between -pi and pi; the bar covers 60 degrees on each side
    float a = std::fmod(angle - heading, 6.2831855f);
    if (a <= -3.1415927f) a += 6.2831855f;
    else if (a > 3.1415927f) a -= 6.2831855f;
    return a;
}

bool LocatorBar::wanted(const Label& l) const {
    switch (l.waypoint ? waypointNames.selected : playerNames.selected) {
        case 1: return true;
        case 2: return l.aimed;
        case 3: {                                              // with the player list key, Tab by default
            const Module* tab = ModuleManager::instance->find("Tablist");
            const int key = tab ? const_cast<Module*>(tab)->getKey() : 0;
            return sdk::isKeyboardDown(key ? key : 9);
        }
    }
    return false;
}

void LocatorBar::drawCompass() {
    struct Way { const char* name; const char* axis; float x, z; };
    static constexpr Way ways[] = {{"S", "+Z", 0, 1}, {"W", "-X", -1, 0}, {"N", "-Z", 0, -1}, {"E", "+X", 1, 0}};
    const float top = (barSize.y - sdk::getTextHeight(1.0f, 6)) * 0.5f + barPosition.y;
    for (const Way& way : ways) {
        const float a = place(std::atan2(way.z, way.x));
        if (!(std::abs(a) <= 1.0471976f)) continue;
        const std::string text = coordinatesNotation ? way.axis : way.name;
        const float left = (barSize.x * 0.5f + (barSize.x - (barSize.y + 2.0f)) * (a / 1.0471976f) * 0.5f + barPosition.x) - sdk::getTextWidth(text, 1.0f, 6) * 0.5f;
        const float far = std::abs(a) / 1.0471976f * 0.5f;     // fainter towards the edges
        if (!compassOutline) { sdk::drawText({left, top}, text, compassColor, 1.0f, 6, false, 1.0f - far); continue; }
        const auto mix = [far](float from, float to) { return far * (to - from) + from; };
        const Color c{mix(compassColor.r, outlineColor.r), mix(compassColor.g, outlineColor.g), mix(compassColor.b, outlineColor.b), 1};
        sdk::drawText({left - 1.0f, top}, text, outlineColor, 1.0f, 6, false);
        sdk::drawText({left + 1.0f, top}, text, outlineColor, 1.0f, 6, false);
        sdk::drawText({left, top - 1.0f}, text, outlineColor, 1.0f, 6, false);
        sdk::drawText({left, top + 1.0f}, text, outlineColor, 1.0f, 6, false);
        sdk::drawText({left, top}, text, c, 1.0f, 6, false);
    }
}

void LocatorBar::drawWaypoints() {
    const auto* list = dynamic_cast<Waypoints*>(ModuleManager::instance->find("Waypoints"));
    if (!list || !list->enabled) return;
    const int here = sdk::backend().dimension;
    const Vec3 eye = sdk::getPlayerPosition();
    const float lineHeight = sdk::getTextHeight(1.0f, 6), top = (barSize.y - lineHeight) * 0.5f + barPosition.y;
    const Vec2 look = sdk::lookRotation();
    const float pitch = look.x * 0.017453292f, yaw = look.y * 0.017453292f;
    const Vec3 ahead{std::cos(pitch) * -std::sin(yaw), -std::sin(pitch), std::cos(pitch) * std::cos(yaw)};
    for (const auto& [name, w] : list->waypoints) {
        if (!list->interdimensional && w.dimension != here) continue;
        if (!list->ignoreWorldCheck && !w.world.empty() && w.world != sdk::getWorldName()) continue;
        float wx = w.position.x, wz = w.position.z;
        if (list->interdimensional && (here == 1) != (w.dimension == 1)) {       // one Nether block is worth eight
            const float k = here == 1 ? 0.125f : 8.0f;
            wx *= k;
            wz *= k;
        }
        const float a = place(std::atan2(wz - eye.z, wx - eye.x));
        if (!(std::abs(a) < 1.0471976f)) continue;
        const std::string plain = sdk::withoutFormat(name);
        if (plain.empty()) continue;
        const std::string initial(1, char(std::toupper(static_cast<unsigned char>(plain[0]))));
        const float width = sdk::getTextWidth(initial, 1.0f, 6);
        const float middle = barSize.x * 0.5f + (barSize.x - (barSize.y + width + 2.0f)) * (a / 1.0471976f) * 0.5f + barPosition.x;
        const Color c{w.color.r, w.color.g, w.color.b, 1};
        sdk::drawText({middle - width * 0.5f, top}, initial, c, 1.0f, 6, true);
        const float dx = wx - eye.x, dy = w.position.y - eye.y, dz = wz - eye.z, square = dz * dz + dx * dx + dy * dy;
        const bool aimed = square > 0 && (dz * ahead.z + dx * ahead.x + dy * ahead.y) / std::sqrt(square) >= 0.9659258f;   // within 15 degrees
        waypointLabels.try_emplace("w" + name, Label{plain, c, {middle, top - lineHeight - 1.0f}, aimed, true});
    }
}

void LocatorBar::mergeLabels(const std::unordered_map<std::string, Label>& from) {
    for (const auto& [key, label] : from) {
        const bool on = wanted(label);
        if (!on && !labels.contains(key)) continue;
        FadingLabel& l = labels[key];
        l.label = label;
        l.wanted = on;
    }
}

void LocatorBar::drawLabels() {
    const std::int64_t now = sdk::clockMillis();
    const float step = std::clamp(float(now - fadedAt) / 1000.0f, 0.0f, 0.1f) / 0.2f;      // a fifth of a second to appear
    fadedAt = now;
    for (auto& [key, l] : labels) l.wanted = false;
    mergeLabels(playerLabels);
    mergeLabels(waypointLabels);
    const float lineHeight = sdk::getTextHeight(1.0f, 6);
    for (auto it = labels.begin(); it != labels.end();) {
        FadingLabel& l = it->second;
        if (l.wanted) l.progress = std::min(l.progress + step, 1.0f);
        else {
            l.progress = std::max(l.progress - step, 0.0f);
            if (l.progress <= 0.0f) { it = labels.erase(it); continue; }
        }
        const float ease = (3.0f - (l.progress + l.progress)) * l.progress * l.progress, scale = ease * 0.2f + 0.8f;
        sdk::drawText({sdk::getTextWidth(l.label.text, scale, 6) * -0.5f + l.label.at.x, (1.0f - scale) * lineHeight + l.label.at.y}, l.label.text, l.label.color, scale, 6, true, ease * 0.85f);
        ++it;
    }
}
