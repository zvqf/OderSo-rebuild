#include "LightOverlay.h"
#include <algorithm>
#include <cmath>
#include <format>
#include "../core/Memory.h"
#include "../sdk/Game.h"

LightOverlay::LightOverlay() : Module(0, Category::Category0, XS("Shows the light level on top of blocks and whether monsters can spawn")) {
    addInt(XS("Radius"), XS("Radius of rendering light levels"), &radius, 15, 2, 20);
    addColor(XS("Spawn color"), XS("The color to use when mobs can spawn on a block"), &spawnColor, Color{0.75f, 0.0f, 0.0f, -1.0f});
    addColor(XS("Night color"), XS("The color to use when mobs can only spawn on a block during night time"), &nightColor, Color{0.75f, 0.75f, 0.0f, -1.0f});
    addColor(XS("Lit color"), XS("The color to use when mobs cannot spawn on a block"), &litColor, Color{0.0f, 0.75f, 0.0f, -1.0f});
    addBool(XS("Show monster spawn"), XS("Shows a square on top of blocks whether monsters can spawn on top of it"), &showMonsterSpawn, true);
    addBool(XS("Show light level"), XS("Shows the light level of a given block"), &showLightLevel, true);
    addBool(XS("Ignore sky light"), XS("Ignores sky light when displaying the light level"), &ignoreSkyLight, false, [this] { return showLightLevel; });
}

// 0x2459e0
std::string LightOverlay::getName() {
    return XS("LightOverlay");
}

// 0x245b40
std::string LightOverlay::getTranslationKey() {
    return XS("mod.light_overlay.name");
}

// 0x245d00
void LightOverlay::onTick() {
    if (!sdk::getLocalPlayer()) return;
    const auto& world = sdk::backend();
    if (!world.blockAt) return;                             // no world (0x173790)
    const Vec3 me = sdk::getPlayerPosition();
    const BlockPos at{int(std::floor(me.x)), int(std::floor(me.y)), int(std::floor(me.z))};
    if (lastBlock.x != at.x || lastBlock.y != at.y || lastBlock.z != at.z || ignoreSkyLight != lastIgnoreSky) {
        lastBlock = at;
        lastIgnoreSky = ignoreSkyLight;
        dirty = true;
    }
    if (_unk99) {                                           // after a world change: wait for the 9 neighbor chunks
        for (int cx = -1; cx < 2; ++cx)
            for (int cz = -1; cz < 2; ++cz)
                if (!world.sectionReady((at.x >> 4) + cx, (at.z >> 4) + cz, at.y)) {
                    dirty = true;
                    spots.clear();
                    return;
                }
        _unk99 = false;
    }
    if (!dirty) return;
    const BlockPos from{at.x - radius, at.y - radius, at.z - radius};
    const int side = radius * 2, height = radius + 4;
    spots.clear();
    for (int x = 0; x < side; ++x)
        for (int y = 1; y < height; ++y)
            for (int z = 0; z < side; ++z) {
                const auto here = world.blockAt({from.x + x, from.y + y, from.z + z});
                if (here && here->id != 0) continue;        // air is needed...
                const BlockPos under{from.x + x, from.y + y - 1, from.z + z};
                const auto floor = world.blockAt(under);    // ...above a solid face that gives no light
                if (!floor || floor->id == 0 || !floor->solidTop || floor->emission > 14) continue;
                spots.push_back({{x, y, z}, world.lightAt(under)});
            }
    dirty = false;
}

// 0x245cd0
void LightOverlay::onEnable() {
    dirty = _unk99 = true;
    lastBlock = {0, -500, 0};
}

// 0x2471f0
void LightOverlay::onFrame() {
    if (sdk::getLocalPlayer()) return;
    lastBlock = {0, -500, 0};
    spots.clear();                          // also empties the list of blocks to draw
    dirty = _unk99 = true;
}

// 0x246690
void LightOverlay::onRenderLevel(void* ctx) {
    if (spots.empty()) return;
    const Vec3 eye = sdk::backend().cameraPosition, me = sdk::getPlayerPosition();
    const float ox = float(int(std::floor(me.x)) - radius) - eye.x, base = float(int(std::floor(me.y)) - radius) + 0.005f, oz = float(int(std::floor(me.z)) - radius) - eye.z;
    const int dimension = sdk::backend().dimension;
    bool skyIgnored = true;
    if (dimension == 0 && !ignoreSkyLight) skyIgnored = unsigned(sdk::getLevelTime() % 24000 - 12501) < 10999u;   // night
    const int limit = dimension == 1 ? 11 : 0;              // the Nether tolerates a light level of 11
    const auto pick = [&](const Spot& s) -> const Color& {
        if (dimension == 0 && s.light.sky > 7 && s.light.block == 0) return nightColor;
        return limit < s.light.block ? litColor : spawnColor;
    };
    sdk::draw::tint({1, 1, 1, 1});
    if (showMonsterSpawn) {
        sdk::draw::begin(sdk::draw::Quads);
        for (const Spot& s : spots) {
            if (base + float(s.at.y) >= eye.y) continue;    // face seen from below
            const float x = float(s.at.x) + ox, y = float(s.at.y) + (base - eye.y), z = float(s.at.z) + oz;
            sdk::draw::color(pick(s), 0.5f);
            sdk::draw::vertex(x + 1.0f, y, z);
            sdk::draw::vertex(x, y, z);
            sdk::draw::vertex(x, y, z + 1.0f);
            sdk::draw::vertex(x + 1.0f, y, z + 1.0f);
        }
        sdk::draw::end();
    }
    if (!showLightLevel) return;
    for (const Spot& s : spots) {
        if (base + float(s.at.y) >= eye.y) continue;
        const int level = skyIgnored ? s.light.block : std::max(s.light.sky, s.light.block);
        Color c = pick(s);
        c.a = 1.0f;
        sdk::draw::groundText({float(s.at.x) + ox + 0.5f, float(s.at.y) + (base - eye.y) + 0.005f, float(s.at.z) + oz + 0.75f}, std::to_string(level), c, 2.0f / 27.0f);
    }
}

// 0x247050
void LightOverlay::onReceivePacket(void* packet, bool* cancel) {
    const int id = sdk::getPacketId(packet);
    if (id == 0x3D) {                                       // ChangeDimension
        lastBlock = {0, -500, 0};
        spots.clear();
        dirty = _unk99 = true;
        return;
    }
    if (id != 0x15) return;                                 // UpdateBlock
    const Vec3 at = sdk::getPlayerPosition();
    const int fy = int(std::floor(at.y));
    const BlockPos from{int(std::floor(at.x)) - radius, fy - radius, int(std::floor(at.z)) - radius};
    const BlockPos b = sdk::at<BlockPos>(packet, 0x30);
    if (b.x < from.x || b.y < from.y || b.z < from.z || b.x >= from.x + radius * 2 || b.z >= from.z + radius * 2 || b.y >= fy + 4) return;
    lastBlock = from;
    dirty = true;
}

// 0x18fcd0
void LightOverlay::vf36() {
    onFrame();
}
