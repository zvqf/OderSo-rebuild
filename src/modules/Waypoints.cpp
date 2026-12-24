#include "Waypoints.h"
#include <algorithm>
#include <cmath>
#include <format>
#include "../core/Memory.h"
#include "../sdk/Game.h"
#include <algorithm>
#include <cmath>
#include <format>

Waypoints::Waypoints() : Module(0, Category::Category0, XS("Shows holograms for user-defined coordinates.")) {
    addFloat(XS("Size"), XS(""), &size, 1.0f, 0.30000001192092896f, 1.600000023841858f);
    addBool(XS("3D"), XS("Renders waypoints in 3D world space"), &_3d, true);
    addBool(XS("Interdimensional"), XS("Display waypoints from different dimensions"), &interdimensional, true);
    addBool(XS("Show Coordinates"), XS(""), &showCoordinates, false);
    addBool(XS("Ignore world check"), XS("Ignore in which world a waypoint was created inside of"), &ignoreWorldCheck, false);
    addBool(XS("Chat Waypoints"), XS("Click coordinates in the opened chat to create a waypoint"), &chatWaypoints, false, {}, true);
}

// 0x179770
std::string Waypoints::getName() {
    return XS("Waypoints");
}

// 0x1798d0
std::string Waypoints::getTranslationKey() {
    return XS("mod.waypoints.name");
}

// 0x179a60
void Waypoints::onFrame() {
    if (_3d || !sdk::getLocalPlayer()) return;
    const int here = sdk::backend().dimension;
    const Vec3 eye = sdk::getPlayerPosition();
    sdk::draw::tint({1, 1, 1, 1});
    for (const auto& [name, w] : waypoints) {
        Vec3 at;
        if (!shown(w, here, at)) continue;
        const Vec3 d{at.x - eye.x, at.y - eye.y, at.z - eye.z};
        const float distance = std::sqrt(d.z * d.z + d.x * d.x + d.y * d.y), visible = fade(d, distance);
        if (visible < 0.01f) continue;
        const std::string text = title(name, w, here, distance);
        float width = sdk::getTextWidth(text, size, 7) + 0.5f;
        const float height = sdk::getTextHeight(size, 7);
        const std::optional<Vec2> spot = sdk::backend().toScreen ? sdk::backend().toScreen(at) : std::nullopt;
        if (!spot) continue;                                   // behind the player
        const float left = spot->x + width * -0.5f, top = spot->y - height;
        std::string where;
        if (showCoordinates) {
            where = coordinates(at);
            width = std::max(width, sdk::getTextWidth(where, size * 0.75f, 7) + 0.5f);
        }
        float bottom = size + size + top + height;
        if (showCoordinates) bottom = bottom + height * 0.75f + size;
        sdk::draw::begin(sdk::draw::Triangles);
        sdk::draw::rect({left - size, size * -1.05f + top, width + left + size, bottom}, w.color, visible * 0.5f * w.color.a);
        sdk::draw::end();
        sdk::drawText({left, top}, text, {1, 1, 1, 1}, size, 7, false, visible);
        if (showCoordinates) sdk::drawText({left, height + size + top}, where, {1, 1, 1, 1}, size * 0.75f, 7, false, visible);
        sdk::draw::flush();
    }
}

// 0x17bf80
void Waypoints::onRenderLevel(void* ctx) {
    if (!_3d) return;
    if (!plate.ready) {                                        // rounded background, drawn once then reused
        sdk::draw::begin(sdk::draw::Triangles);
        sdk::draw::roundedInBatch({-50, -25}, {100, 50}, 5, {1, 1, 1, 1}, 8.4f);
        sdk::draw::keep(plate);
    }
    if (!sdk::getLocalPlayer()) return;
    const sdk::Backend& game = sdk::backend();
    const Vec3 eye = game.cameraPosition;
    const auto tall = [&game](const std::string& s) { return game.labelHeight ? game.labelHeight(s) : 9.0f; };
    for (const auto& [name, w] : waypoints) {
        Vec3 at;
        if (!shown(w, game.dimension, at)) continue;
        Vec3 d{at.x - eye.x, at.y - eye.y, at.z - eye.z};
        const float distance = std::sqrt(d.z * d.z + d.x * d.x + d.y * d.y);
        const std::string text = title(name, w, game.dimension, distance), where = showCoordinates ? coordinates(at) : "";
        if (distance > 30.0f) {                                // beyond 30 blocks, brought back to 30 in the same direction
            const float length = std::sqrt(d.z * d.z + d.x * d.x + d.y * d.y);
            d = {d.x / length * 30.0f, d.y / length * 30.0f, d.z / length * 30.0f};
        }
        float width = sdk::getTextWidth(text, 1.0f, 2), height = tall(text);
        if (showCoordinates) {
            width = std::max(sdk::getTextWidth(where, 1.0f, 2), width);
            height = height + 2.0f + tall(where);
        }
        const float near = std::min(distance, 30.0f), part = near / 30.0f;
        const float k = (part < 0.33333334f ? 0.025000002f : part * 0.075f) * size;
        const float alpha = distance < 10.0f ? std::max(distance / 10.0f, 0.1f) : 1.0f;
        sdk::draw::push();
        sdk::draw::translate(d.x, d.y, d.z);
        sdk::draw::rotate(game.cameraRotation);
        sdk::draw::scale((width + 8.0f) / 100.0f * k, (height + 8.0f) / -50.0f * k, k);
        sdk::draw::tint({w.color.r, w.color.g, w.color.b, alpha * w.color.a});
        sdk::draw::replay(plate);
        sdk::draw::tint({1, 1, 1, 1});
        sdk::draw::pop();
        // the text is slightly in front of the background
        const float ahead = (1.0f / near + 1.0f / near) * std::sqrt(d.z * d.z + d.x * d.x + d.y * d.y) * -0.03f;
        sdk::draw::push();
        sdk::draw::translate(d.x, d.y, d.z);
        sdk::draw::translate(d.x * ahead, d.y * ahead, d.z * ahead);
        sdk::draw::rotate(game.cameraRotation);
        sdk::draw::scale(k, -k, k);
        sdk::draw::label3D(sdk::getTextWidth(text, 1.0f, 2) * -0.5f, height * -0.5f, text, {1, 1, 1, 1});
        if (showCoordinates) sdk::draw::label3D(sdk::getTextWidth(where, 1.0f, 2) * -0.5f, 2.0f, where, {1, 1, 1, 1});
        sdk::draw::pop();
    }
}

// 0x17e390
void Waypoints::loadConfig(const Json& json) {
    Module::loadConfig(json);
    waypoints.clear();
    const std::string self = getDisplayName();
    if (!json.contains(self) || !json.at(self).contains(XS("list"))) return;
    const Json list = json.at(self).at(XS("list"));
    if (!list.isObject()) return;
    for (const auto& [name, entry] : list.object()) {
        Waypoint w;
        const Json &pos = entry.at(XS("pos")), &color = entry.at(XS("color"));
        w.position = {pos.at(XS("x")).number<float>(), pos.at(XS("y")).number<float>(), pos.at(XS("z")).number<float>()};
        w.dimension = entry.at(XS("dim")).number<int>();
        w.color = {color.at(XS("r")).number<float>(), color.at(XS("g")).number<float>(), color.at(XS("b")).number<float>(), color.at(XS("a")).number<float>()};
        w.world = entry.at(XS("world")).string();
        std::string key = name;
        std::replace(key.begin(), key.end(), ' ', '_');     // commands split their arguments on spaces
        waypoints[key] = w;
    }
}

// 0x182f20
void Waypoints::saveConfig(Json& json) {
    Module::saveConfig(json);
    for (const auto& [name, w] : waypoints) {
        Json entry;
        entry[XS("pos")][XS("x")] = w.position.x;
        entry[XS("pos")][XS("y")] = w.position.y;
        entry[XS("pos")][XS("z")] = w.position.z;
        entry[XS("dim")] = w.dimension;
        entry[XS("color")][XS("r")] = w.color.r;
        entry[XS("color")][XS("g")] = w.color.g;
        entry[XS("color")][XS("b")] = w.color.b;
        entry[XS("color")][XS("a")] = w.color.a;
        entry[XS("world")] = w.world;
        json[getDisplayName()][XS("list")][name] = entry;    // no "list" when there are no waypoints
    }
}

bool Waypoints::add(const std::string& name, Vec3 position, int dimension, Color color, const std::string& world) {
    return waypoints.emplace(name, Waypoint{position, dimension, color, world}).second;
}

bool Waypoints::shown(const Waypoint& w, int here, Vec3& at) const {
    // at: position converted to the player's dimension (one Nether block is worth eight)
    if (!interdimensional && w.dimension != here) return false;
    if (!ignoreWorldCheck && !w.world.empty() && w.world != sdk::getWorldName()) return false;
    at = w.position;
    if ((here == 1) != (w.dimension == 1)) {
        const float k = here == 1 ? 0.125f : 8.0f;
        at.x *= k;
        at.z *= k;
    }
    return true;
}

std::string Waypoints::title(const std::string& name, const Waypoint& w, int here, float distance) {
    std::string text = std::format("{} ({:.0f}m", sdk::withoutFormat(name), distance);
    if (w.dimension != here) text += w.dimension == 1 ? ", nether" : w.dimension == 2 ? ", end" : ", overworld";
    return text + ")";
}

std::string Waypoints::coordinates(Vec3 at) {
    return std::format("({:.1f}, {:.1f}, {:.1f})", at.x, at.y, at.z);
}

float Waypoints::fade(Vec3 d, float distance) {
    // far from the center of the screen the waypoint fades; the solid area shrinks with distance
    if (distance <= 30.0f) return 1;
    const Vec2 look = sdk::backend().playerRotation;
    float up = std::asin(d.y / std::sqrt(d.z * d.z + d.x * d.x + d.y * d.y)) * -57.295776f - look.x;
    float side = std::atan2(d.x, d.z) * -57.295776f - look.y;
    while (up > 90.0f) up -= 180.0f;
    while (up < -90.0f) up += 180.0f;
    while (side > 180.0f) side -= 360.0f;
    while (side < -180.0f) side += 360.0f;
    const float clear = std::lerp(40.0f, 15.0f, std::min((distance - 30.0f) / 300.0f, 1.0f));
    const float faint = std::lerp(0.6f, 0.3f, std::min((distance - 30.0f) / 50.0f, 1.0f));
    const float away = std::sqrt(up * up + side * side);
    if (away < clear) return 1;
    return away <= clear + 10.0f ? std::lerp(1.0f, faint, (away - clear) / 10.0f) : faint;
}
