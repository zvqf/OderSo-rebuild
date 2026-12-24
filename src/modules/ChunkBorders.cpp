#include "ChunkBorders.h"
#include <algorithm>
#include <cmath>
#include <format>
#include "../core/Memory.h"
#include "../sdk/Game.h"
#include "../core/ModuleManager.h"
#include "ClickGui.h"

ChunkBorders::ChunkBorders() : Module(0, Category::Category0, XS("Displays chunk borders")) {
    addBool(XS("Show grid"), XS(""), &showGrid, true);
    addColor(XS("Grid color"), XS(""), &gridColor, Color{1.0f, 1.0f, 0.0f, 1.0f}, [this] { return showGrid; });
    addBool(XS("Show cell borders"), XS("Displays the cell borders (every 4th block)"), &showCellBorders, false);
    addColor(XS("Cell border color"), XS(""), &cellBorderColor, Color{1.0f, 0.0f, 0.6078431606292725f, 0.6078431606292725f}, [this] { return showCellBorders; });
    addColor(XS("Cell side color"), XS(""), &cellSideColor, Color{1.0f, 0.0f, 0.0f, 0.5f});
    addColor(XS("Cube outline color"), XS(""), &cubeOutlineColor, Color{0.25f, 0.25f, 1.0f, 1.0f});
}

// 0x3a3fa0
std::string ChunkBorders::getName() {
    return XS("ChunkBorders");
}

// 0x3a4100
std::string ChunkBorders::getTranslationKey() {
    return XS("mod.chunk_borders.name");
}

// 0x3a4290
void ChunkBorders::onEnable() {
    lastShowGrid = showGrid;
    lastGridColor = gridColor;
    lastShowCellBorders = showCellBorders;
    lastCellBorderColor = cellBorderColor;
    lastCellSideColor = cellSideColor;
    lastCubeOutlineColor = cubeOutlineColor;
    dirty = true;
    if (!sdk::getLocalPlayer()) return;
    const Vec3 at = sdk::getPlayerPosition();
    lastChunk = {int(std::floor(at.x)) >> 4, int(std::floor(at.z)) >> 4};
}

// 0x3a4420
void ChunkBorders::onRenderLevel(void* ctx) {
    if (!sdk::getLocalPlayer()) return;
    const auto* menu = dynamic_cast<ClickGui*>(ModuleManager::instance->find("ClickGui"));
    const auto differs = [](Color a, Color b) { return a.r != b.r || a.g != b.g || a.b != b.b || a.a != b.a; };
    if (menu && menu->enabled && (showGrid != lastShowGrid || differs(gridColor, lastGridColor) || showCellBorders != lastShowCellBorders
            || differs(cellBorderColor, lastCellBorderColor) || differs(cellSideColor, lastCellSideColor) || differs(cubeOutlineColor, lastCubeOutlineColor))) {
        lastShowGrid = showGrid;
        lastGridColor = gridColor;
        lastShowCellBorders = showCellBorders;
        lastCellBorderColor = cellBorderColor;
        lastCellSideColor = cellSideColor;
        lastCubeOutlineColor = cubeOutlineColor;
        dirty = true;
    }
    const Vec3 feet = sdk::getPlayerPosition(), camera = sdk::backend().cameraPosition;
    const ChunkPos chunk{int(std::floor(feet.x)) >> 4, int(std::floor(feet.z)) >> 4};
    if (chunk.x != lastChunk.x || chunk.z != lastChunk.z) {
        lastChunk = chunk;
        dirty = true;
    }
    if (dirty || !mesh.ready) {
        dirty = false;
        mesh.ready = false;
        drawFrom(camera);
        sdk::draw::keep(mesh);
        meshOrigin = camera;
    }
    sdk::draw::tint({1, 1, 1, 1});
    sdk::draw::push();
    sdk::draw::translate(meshOrigin.x - camera.x, meshOrigin.y - camera.y, meshOrigin.z - camera.z);
    sdk::draw::replay(mesh);
    sdk::draw::pop();
}

void ChunkBorders::drawFrom(Vec3 origin) {
    const auto dot = [origin](float px, float py, float pz) { sdk::draw::vertex(px - origin.x, py - origin.y, pz - origin.z); };
    const float x0 = float(lastChunk.x * 16), z0 = float(lastChunk.z * 16);
    const float low = float(sdk::backend().minHeight), high = float(sdk::backend().maxHeight);
    // each line starts and ends transparent, so it is not joined to the next one
    const auto pillar = [&](float px, float pz, Color edge, Color c, bool twice) {
        sdk::draw::color(edge, 0.0f); dot(px, low, pz);
        sdk::draw::color(c); dot(px, low, pz); dot(px, low, pz);
        if (twice) sdk::draw::color(c);
        dot(px, high, pz); dot(px, high, pz);
        sdk::draw::color(edge, 0.0f); dot(px, high, pz); dot(px, high, pz); dot(px, low, pz);
    };
    const auto ring = [&](float py, Color edge, Color c) {
        const float x1 = x0 + 16, z1 = z0 + 16;
        sdk::draw::color(edge, 0.0f); dot(x0, py, z0);
        sdk::draw::color(c);
        dot(x0, py, z0); dot(x0, py, z0); dot(x0, py, z1); dot(x0, py, z1); dot(x1, py, z1);
        dot(x1, py, z1); dot(x1, py, z0); dot(x1, py, z0); dot(x0, py, z0); dot(x0, py, z0);
        sdk::draw::color(edge, 0.0f); dot(x0, py, z0);
    };
    // one line out of four is a boundary of an 8-block cell (4 for the vertical ones)
    const auto pick = [&](bool cell) -> const Color* {
        if (cell && showCellBorders) return &cellBorderColor;
        return showGrid ? &gridColor : nullptr;
    };
    sdk::draw::lines();
    for (int i = -16; i <= 32; i += 16)
        for (int j = -16; j <= 32; j += 16)
            if (i < 0 || i > 16 || j < 0 || j > 16) pillar(x0 + float(i), z0 + float(j), cellSideColor, cellSideColor, false);
    for (int i = 2; i < 16; i += 2)
        if (const Color* c = pick(!(i & 2))) { pillar(x0 + float(i), z0, gridColor, *c, true); pillar(x0 + float(i), z0 + 16, gridColor, *c, true); }
    for (int i = 2; i < 16; i += 2)
        if (const Color* c = pick(!(i & 2))) { pillar(x0, z0 + float(i), gridColor, *c, true); pillar(x0 + 16, z0 + float(i), gridColor, *c, true); }
    for (int h = int(low); h <= int(high); h += 2)
        if (h & 15)
            if (const Color* c = pick(!(h & 7))) ring(float(h), gridColor, *c);
    for (int i = 0; i <= 16; i += 16)
        for (int j = 0; j <= 16; j += 16) pillar(x0 + float(i), z0 + float(j), cubeOutlineColor, cubeOutlineColor, false);
    for (int h = int(low); h <= int(high); h += 16) ring(float(h), cubeOutlineColor, cubeOutlineColor);
}
