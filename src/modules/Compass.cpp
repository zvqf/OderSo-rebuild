#include "Compass.h"
#include <algorithm>
#include <cmath>
#include <format>
#include "../core/Memory.h"
#include "../sdk/Game.h"
#include <map>
#include "../core/ModuleManager.h"
#include "Waypoints.h"

Compass::Compass() : HudModule(0, Category::Category4, XS("Compass.")) {
    addFloat(XS("Size"), XS(""), &size, 1.0f, 0.5f, 2.0f);
    addColor(XS("Color"), XS(""), &color, Color{1.0f, 1.0f, 1.0f, 0.5f});
    addInt(XS("Range"), XS("Horizontal range"), &range, 90, 45, 180);
    addBool(XS("Show Waypoints"), XS("Shows waypoints set with .waypoints"), &showWaypoints, true);
}

// 0x3ccc60
std::string Compass::getName() {
    return XS("Compass");
}

// 0x3ccdb0
std::string Compass::getTranslationKey() {
    return XS("mod.compass.name");
}

// 0x3cf470
std::vector<std::string> Compass::getAliases() {
    return {XS("directionhud")};
}

// 0x3ccf50
void Compass::initPosition() {
    if (x != -1.0f || y != -1.0f) return;
    x = sdk::getGuiData().width * 0.5f - 90.0f;
    y = 15.0f;
    centeredVertically = true;
}

// 0x3cd020
void Compass::render() {
    if (!sdk::getLocalPlayer()) return;
    const Vec2 p = getPosition(x, y), s = getSize();
    std::multimap<int, std::string> marks;                  // heading -> waypoint name
    if (auto* list = showWaypoints ? dynamic_cast<Waypoints*>(ModuleManager::instance->find("Waypoints")) : nullptr) {
        const Vec3 cam = sdk::backend().cameraPosition;
        for (const auto& [name, w] : list->waypoints) {
            if (w.dimension != sdk::backend().dimension) continue;
            if (!list->ignoreWorldCheck && !w.world.empty() && w.world != sdk::getWorldName()) continue;
            const float heading = std::atan2(w.position.x - cam.x, w.position.z - cam.z) * -57.295776f + 180.0f;
            marks.emplace(int(std::round(heading)) % 360, name);
        }
    }
    const int heading = int(sdk::backend().playerRotation.y + 180.0f);
    const float middle = s.x * 0.5f + p.x, top = p.y;
    std::vector<Vec2> placed;                               // extent of the names already written
    sdk::draw::begin(sdk::draw::Triangles);
    for (int i = -range; i <= range; ++i) {
        int degree = (heading + i) % 360;
        if (degree < 0) degree += 360;
        const int away = std::abs(i);
        const float quarter = float(range) * 0.25f, left = float(range) - float(away);
        float tick = color.a, label = color.a;              // fades at the edges; lines also fade in the center
        if (left < quarter) tick = label = std::lerp(0.0f, color.a, left / quarter);
        else if (away < 10) tick = std::lerp(0.0f, color.a, (float(away) - 5.0f) / 5.0f);
        const float at = float(i) * size + middle;
        if (degree % 45 == 0) {
            static constexpr const char* names[] = {"N", "NE", "E", "SE", "S", "SW", "W", "NW"};
            const std::string name = names[degree / 45];
            sdk::drawText({sdk::getTextWidth(name, size, 7) * -0.5f + at, size * 15.0f + top}, name, {color.r, color.g, color.b, label}, size, 7, false, label);
        }
        for (auto [it, last] = marks.equal_range(degree); it != last; ++it) {
            std::string name = it->second;
            for (char& c : name) c = char(std::toupper(c));
            const float w = sdk::getTextWidth(name, size * 0.75f, 7), x0 = w * -0.5f + at, x1 = w + x0;
            const auto rows = std::count_if(placed.begin(), placed.end(), [&](Vec2 o) { return x0 < o.y && o.x < x1; });
            placed.push_back({x0, x1});
            sdk::drawText({x0, float(rows + 1) * 5.0f * size + (size * 17.0f + top)}, name, color, size * 0.75f, 7, false, label);
        }
        if (i == 0 || tick <= 0.0f) continue;
        if (degree % 15 == 0) {
            const float half = size * 0.5f;
            sdk::draw::rect({at - half, top, half + at, size * 5.0f + top}, color, tick);
            const std::string text = std::to_string(degree);
            sdk::drawText({at + sdk::getTextWidth(text, size * 0.75f, 7) * -0.5f, size * 5.0f + top}, text, {color.r, color.g, color.b, tick}, size * 0.75f, 7, false, tick);
        } else if (degree % 5 == 0)
            sdk::draw::rect({at - size * 0.25f, size + top, size * 0.25f + at, size * 4.0f + top}, color, tick);
    }
    const float half = size * 0.5f;
    sdk::draw::rect({middle - half, top, half + middle, size * 10.0f + top}, color, color.a);
    sdk::draw::end();
    const std::string text = std::to_string(heading % 360);
    sdk::drawText({middle + sdk::getTextWidth(text, size * 0.75f, 7) * -0.5f, size * 10.0f + top}, text, color, size * 0.75f, 7, false, color.a);
}

// 0x3cf420
Vec2 Compass::getSize() {
    return {static_cast<float>(range * 2) * size, (showWaypoints ? 27.0f : 22.0f) * size};
}
