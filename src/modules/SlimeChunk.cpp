#include "SlimeChunk.h"
#include <algorithm>
#include <cmath>
#include <format>
#include "../core/Memory.h"
#include "../sdk/Game.h"
#include <random>

SlimeChunk::SlimeChunk() : Module(0, Category::Category0, XS("Displays slime chunks around you")) {
    addInt(XS("Radius"), XS("Chunk radius to check"), &radius, 5, 1, 32);
    addBool(XS("Fixed height"), XS(""), &fixedHeight, true);
    addFloat(XS("Y position"), XS(""), &yPosition, -64.0f, -96.0f, 340.0f, [this] { return fixedHeight; });
    addFloat(XS("Vertical camera offset"), XS(""), &verticalCameraOffset, -64.0f, -128.0f, 64.0f, [this] { return !fixedHeight; });
    addColor(XS("Color"), XS("Color of the chunks"), &color, Color{0.0f, 1.0f, 0.0f, 0.25f});
    addColor(XS("Outline color"), XS("Color of the chunk outlines"), &outlineColor, Color{0.0f, 1.0f, 0.0f, 0.5f});
    addFloat(XS("Outline thickness"), XS("Thickness of the chunk outlines"), &outlineThickness, 0.5f, 0.10000000149011612f, 2.0f);
}

// 0x206900
std::string SlimeChunk::getName() {
    return XS("SlimeChunk");
}

// 0x206a70
std::string SlimeChunk::getTranslationKey() {
    return XS("mod.slime_chunk.name");
}

// 0x206c00
void SlimeChunk::onRenderLevel(void* ctx) {
    if (!sdk::getLocalPlayer()) return;
    // (the DLL only checks the camera; without a player it would crash)
    if (sdk::backend().dimension != 0) return;               // surface uniquement
    const Vec3 at = sdk::getPlayerPosition(), cam = sdk::backend().cameraPosition;
    const int cx = int(std::floor(at.x)) >> 4, cz = int(std::floor(at.z)) >> 4;
    sdk::draw::tint({1, 1, 1, 1});
    sdk::draw::begin(sdk::draw::Triangles);
    for (int dx = -radius; dx <= radius; ++dx)
        for (int dz = -radius; dz <= radius; ++dz) {
            const int chunkX = cx + dx, chunkZ = cz + dz;
            // Bedrock rule: first draw of a Mersenne Twister, one chunk out of ten
            std::mt19937 random(std::uint32_t(chunkX) * 0x1F1F1F1Fu ^ std::uint32_t(chunkZ));
            if (random() % 10 != 0) continue;
            const float h = fixedHeight ? yPosition - cam.y : verticalCameraOffset;
            // the DLL compares a relative height to the camera's absolute height: kept as is
            const bool above = fixedHeight ? h > cam.y : verticalCameraOffset > 0.0f;
            const float x0 = float(chunkX * 16) - cam.x, z0 = float(chunkZ * 16) - cam.z, x1 = x0 + 16.0f, z1 = z0 + 16.0f, t = outlineThickness;
            const auto face = [&](float a, float b, float c, float d) {   // flipped when seen from below
                if (above) std::swap(c, d);
                sdk::draw::vertex(a, h, c); sdk::draw::vertex(a, h, d); sdk::draw::vertex(b, h, c);
                sdk::draw::vertex(a, h, d); sdk::draw::vertex(b, h, d); sdk::draw::vertex(b, h, c);
            };
            sdk::draw::color(color);
            face(x0 + t, x1 - t, z0 + t, z1 - t);
            sdk::draw::color(outlineColor);
            face(x0, x1, z0, z0 + t);
            face(x0, x0 + t, z0 + t, z1);
            face(x1 - t, x1, z0 + t, z1);
            face(x0 + t, x1 - t, z1 - t, z1);
        }
    sdk::draw::end();
}
