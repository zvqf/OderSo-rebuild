#include "BlockOverlay.h"
#include <algorithm>
#include <cmath>
#include <format>
#include "../core/Memory.h"
#include "../sdk/Game.h"
#include <format>

BlockOverlay::BlockOverlay() : Module(0, Category::Category0, XS("Displays an image at the block you're looking at")) {
    addBool(XS("Show through blocks"), XS(""), &showThroughBlocks, false);
    addColor(XS("Color"), XS(""), &color, Color{1.0f, 1.0f, 1.0f, 1.0f});
    addBool(XS("Full block"), XS("Covers the full block instead of just the side you're looking at"), &fullBlock, false);
}

// 0x4d86d0
std::string BlockOverlay::getName() {
    return XS("BlockOverlay");
}

// 0x4d8830
std::string BlockOverlay::getTranslationKey() {
    return XS("mod.block_overlay.name");
}

// 0x4d89c0
void BlockOverlay::onEnable() {
    if (sdk::fileExists(XS("BlockOverlay/") + image)) return;
    sdk::log(std::format("Custom overlay file not found: {}! Please add the file or a custom image and set it via .setoverlay! Folder has been copied to your clipboard", image));
    sdk::setClipboard(XS("%localappdata%/OderSoClient/Images/BlockOverlay"));
    if (enabled) disable();
}

// 0x4d9820
void BlockOverlay::onRenderLevel(void* ctx) {
    if (!sdk::getLocalPlayer() || !sdk::backend().hasLevel) return;
    const sdk::HitResult& hit = sdk::backend().hit;
    if (hit.type != 0 || sdk::screenName() != XS("hud_screen")) return;
    const bool animated = image.ends_with(XS(".gif"));
    const std::string frame = animated && sdk::backend().gifFrame ? sdk::backend().gifFrame(image) : "";
    if (animated && frame.empty()) return;
    const std::optional<sdk::Box>& box = sdk::backend().targetBox;
    if (!box) return;
    sdk::draw::tint({1, 1, 1, 1});
    sdk::draw::begin(sdk::draw::Triangles);
    sdk::draw::colorRGBA(color.r, color.g, color.b, color.a);
    if (fullBlock) for (int side = 0; side < 6; ++side) face(*box, side);
    else face(*box, hit.face);
    sdk::draw::endTexturedFile(animated ? frame : XS("BlockOverlay\\") + image, showThroughBlocks);
}

// 0x4dab20
void BlockOverlay::loadConfig(const Json& json) {
    Module::loadConfig(json);
    const std::string name = getDisplayName();
    if (!json.contains(name) || json.at(name).isNull()) return;
    const Json saved = json.at(name);
    if (saved.contains(XS("image")) && !saved.at(XS("image")).isNull()) image = saved.at(XS("image")).string();
}

// 0x4db370
void BlockOverlay::saveConfig(Json& json) {
    Module::saveConfig(json);
    json[getDisplayName()][XS("image")] = image;
}

void BlockOverlay::face(const sdk::Box& box, int side) {
    const Vec3 eye = sdk::backend().cameraPosition;
    const Vec3 a{box.min.x - eye.x, box.min.y - eye.y, box.min.z - eye.z};
    const Vec3 b{box.max.x - box.min.x + a.x, box.max.y - box.min.y + a.y, box.max.z - box.min.z + a.z};
    constexpr float out = 0.01f;                               // lifted off the block
    Vec3 v[4];
    switch (side) {
        case 0: { const float y = a.y - out; v[0] = {a.x, y, a.z}; v[1] = {a.x, y, b.z}; v[2] = {b.x, y, a.z}; v[3] = {b.x, y, b.z}; break; }
        case 1: { const float y = b.y + out; v[0] = {a.x, y, a.z}; v[1] = {b.x, y, a.z}; v[2] = {a.x, y, b.z}; v[3] = {b.x, y, b.z}; break; }
        case 2: { const float z = a.z - out; v[0] = {b.x, b.y, z}; v[1] = {a.x, b.y, z}; v[2] = {b.x, a.y, z}; v[3] = {a.x, a.y, z}; break; }
        case 3: { const float z = b.z + out; v[0] = {a.x, b.y, z}; v[1] = {b.x, b.y, z}; v[2] = {a.x, a.y, z}; v[3] = {b.x, a.y, z}; break; }
        case 4: { const float x = a.x - out; v[0] = {x, b.y, a.z}; v[1] = {x, b.y, b.z}; v[2] = {x, a.y, a.z}; v[3] = {x, a.y, b.z}; break; }
        case 5: { const float x = b.x + out; v[0] = {x, b.y, b.z}; v[1] = {x, b.y, a.z}; v[2] = {x, a.y, b.z}; v[3] = {x, a.y, a.z}; break; }
        default: break;
    }
    for (const int k : {0, 2, 1, 2, 3, 1}) sdk::draw::vertexUV(v[k].x, v[k].y, v[k].z, float(k & 1), float(k >> 1));
}
