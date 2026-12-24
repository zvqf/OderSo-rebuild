#include "Minimap.h"
#include <algorithm>
#include <cmath>
#include <format>
#include "../core/Memory.h"
#include "../sdk/Game.h"
#include <algorithm>
#include <cmath>
#include <random>

Minimap::Minimap() : HudModule(0, Category::Category0, XS("Displays a small map of your surroundings")) {
    addButton(XS("Clear chunks"), XS("Clears the cached chunks"), [this] { clearChunks = true; }, XS("Clear"));
    addBool(XS("Update"), XS("Updates Minimap chunks when a block is placed/destroyed"), &update, true);
    addBool(XS("Check generated"), XS("Checks whether chunks are generated for world rendering before trying to generate map data"), &checkGenerated, false);
    addBool(XS("Update on delay"), XS("Updates chunks after a specific delay"), &updateOnDelay, true);
    addInt(XS("Update delay"), XS("Update delay in seconds"), &updateDelay, 4, 1, 10, [this] { return updateOnDelay; });
    addInt(XS("Radius"), XS("Chunk radius to use"), &radius, 2, 1, 5);
    addFloat(XS("Size"), XS("Size of the minimap"), &size, 128.0f, 32.0f, 196.0f);
    addBool(XS("Chunk borders"), XS("Displays chunk borders"), &chunkBorders, false);
    addColor(XS("Chunk border color"), XS(""), &chunkBorderColor, Color{1.0f, 1.0f, 0.0f, 1.0f}, [this] { return chunkBorders; });
    addBool(XS("Slime chunks"), XS("Shows whether a chunk is a slime chunk or not"), &slimeChunks, false);
    addColor(XS("Slime chunk color"), XS(""), &slimeChunkColor, Color{0.0f, 1.0f, 0.0f, 0.5f}, [this] { return slimeChunks; });
    addBool(XS("Map background"), XS("Uses the map background as a background for the minimap"), &mapBackground, true);
    addBool(XS("Player icon"), XS("Draws a player icon at the player's position on the minimap"), &playerIcon, true);
    addFloat(XS("Icon size"), XS("Size of the player position indicator"), &iconSize, 8.0f, 4.0f, 32.0f, [this] { return playerIcon; });
}

// 0x268160
std::string Minimap::getName() {
    return XS("Minimap");
}

// 0x2682b0
std::string Minimap::getTranslationKey() {
    return XS("mod.minimap.name");
}

// 0x268450
void Minimap::onEnable() {
    tiles.clear();                                          // 0x268460, starts from an empty map
}

// 0x268590
void Minimap::onFrame() {
    if (!sdk::getLocalPlayer() || sdk::screenName() == XS("nether_loading_progress_screen") || clearChunks) {
        clearChunks = false;
        tiles.clear();
        return;
    }
    const Vec3 at = sdk::getPlayerPosition();
    const int cx = static_cast<int>(std::floor(at.x)) >> 4 & ~1, cz = static_cast<int>(std::floor(at.z)) >> 4 & ~1;
    if (updateOnDelay) {
        const std::int64_t oldest = sdk::clockMillis() + updateDelay * -1000;
        for (int i = -radius; i < radius; ++i)
            for (int j = -radius; j < radius; ++j)
                if (const auto it = tiles.find(key(cx + i * 2, cz + j * 2)); it != tiles.end() && it->second.time < oldest) tiles.erase(it);
    }
    if (update) {
        for (const ChunkPos& c : updatedChunks) tiles.erase(key(c.x, c.z));
        updatedChunks.clear();
    }
    // in a spiral from the player, one tile per frame
    const auto missing = [&](int x, int z) { return !tiles.contains(key(x, z)) && buildTile(x, z); };
    if (missing(cx, cz) || radius < 0) return;
    constexpr int stepX[] = {2, 0, -2, 0}, stepZ[] = {0, 2, 0, -2};
    int x = cx, z = cz, side = 0;
    for (int length = 1;; ++length) {
        for (int leg = 0; leg < 2; ++leg, side = side + 1 & 3)
            for (int k = 0; k < length; ++k) {
                x += stepX[side]; z += stepZ[side];
                if (missing(x, z)) return;
            }
        if (radius * 2 < length) return;
    }
}

// 0x269a30
void Minimap::onReceivePacket(void* packet, bool* cancel) {
    // UpdateBlock (0x15): the chunk touched will be redrawn (by groups of 2 x 2 chunks)
    if (sdk::getPacketId(packet) != 0x15 || !update) return;
    updatedChunks.push_back({sdk::at<int>(packet, 0x30) >> 4 & ~1, sdk::at<int>(packet, 0x38) >> 4 & ~1});
}

// 0x269ae0
void Minimap::initPosition() {
    if (x != -1.0f || y != -1.0f) return;
    x = 213.0f;
    y = 10.0f;
    anchor.selected = 1;
}

// 0x269e00
void Minimap::render() {
    if (!sdk::getLocalPlayer()) return;
    const Vec3 player = sdk::getPlayerPosition();
    const Vec2 at = getPosition(x, y);
    prepare();
    if (mapBackground) {
        sdk::draw::push();
        const float margin = size * -0.046875f;
        sdk::draw::translate(margin + at.x, margin + at.y, 0);
        sdk::draw::scale(size * 0.09375f + size);
        sdk::draw::replayTextured(background, XS("textures/map/map_background"));
        sdk::draw::pop();
    }
    const int cx = static_cast<int>(std::floor(player.x)) >> 4 & ~1, cz = static_cast<int>(std::floor(player.z)) >> 4 & ~1;
    const float right = at.x + size, bottom = at.y + size, chunk = size / static_cast<float>(radius * 2), half = size * 0.5f;
    const Vec2 center{at.x + half, half + at.y};
    const float offsetX = (player.x - static_cast<float>(cx << 4)) * -0.0625f * chunk + center.x, offsetY = (player.z - static_cast<float>(cz << 4)) * -0.0625f * chunk + center.y;
    sdk::draw::clip(at, {size, size});
    const int reach = (radius & 1) + radius;
    const float tileSize = chunk + chunk, pixel = tileSize * 0.03125f;
    for (int i = -reach; i <= reach; i += 2)
        for (int j = -reach; j <= reach; j += 2) {
            const auto it = tiles.find(key(cx + i, cz + j));
            const float left = static_cast<float>(i) * chunk + offsetX, top = static_cast<float>(j) * chunk + offsetY;
            if (it == tiles.end() || at.x >= tileSize + left || at.y >= tileSize + top || left >= right || top >= bottom) continue;
            sdk::draw::push();
            sdk::draw::translate(left, top, 0);
            sdk::draw::scale(pixel, pixel, 0);
            sdk::draw::replay(it->second.mesh);
            sdk::draw::pop();
        }
    const auto visible = [&](float left, float top) { return at.x < chunk + left && at.y < chunk + top && left < right && top < bottom; };
    const auto box = [](float left, float top, float width, float height) {
        sdk::draw::vertex(left, top); sdk::draw::vertex(left, top + height); sdk::draw::vertex(left + width, top + height);
        sdk::draw::vertex(left, top); sdk::draw::vertex(left + width, top + height); sdk::draw::vertex(left + width, top);
    };
    if (slimeChunks || chunkBorders) {
        sdk::draw::begin(sdk::draw::Triangles);
        if (chunkBorders) {
            sdk::draw::color(chunkBorderColor);
            for (int i = -1 - radius; i <= radius + 1; ++i)
                for (int j = -1 - radius; j <= radius + 1; ++j) {
                    const float left = static_cast<float>(i) * chunk + offsetX, top = static_cast<float>(j) * chunk + offsetY;
                    if (!visible(left, top)) continue;
                    if (at.x < left + 1.0f) box(std::max(left, at.x), std::max(top, at.y), 1.0f, chunk);
                    if (at.y < top + 1.0f) box(std::max(left + 1.0f, at.x), std::max(top, at.y), chunk + -1.0f, 1.0f);
                }
        }
        if (slimeChunks) {
            sdk::draw::color(slimeChunkColor);
            for (int i = -1 - radius; i <= radius + 1; ++i)
                for (int j = -1 - radius; j <= radius + 1; ++j) {
                    std::mt19937 random(static_cast<std::uint32_t>(cx + i) * 0x1F1F1F1Fu ^ static_cast<std::uint32_t>(cz + j));
                    if (random() % 10 != 0) continue;            // same rule as SlimeChunk
                    const float left = static_cast<float>(i) * chunk + offsetX, top = static_cast<float>(j) * chunk + offsetY;
                    if (!visible(left, top)) continue;
                    if (chunkBorders) box(left + 1.0f, top + 1.0f, chunk + -1.0f, chunk + -1.0f);
                    else box(left, top, chunk, chunk);
                }
        }
        sdk::draw::end();
    }
    sdk::draw::unclip();
    if (!playerIcon) return;
    sdk::draw::push();
    sdk::draw::translate(center.x, center.y, 0);
    sdk::draw::scale(iconSize);
    sdk::draw::spin((sdk::backend().headYaw + 180.0f) * 0.017453292f);
    sdk::draw::replayTextured(icon, XS("textures/map/map_icons"));
    sdk::draw::pop();
}

// 0x26c720
Vec2 Minimap::getSize() {
    return {size, size};
}

std::uint64_t Minimap::key(int cx, int cz) {
    return static_cast<std::uint32_t>(cx) | static_cast<std::uint64_t>(static_cast<std::uint32_t>(cz)) << 32;
}

bool Minimap::ready(int cx, int cz) const {
    // chunk fully loaded (and generated, if asked)
    const auto c = sdk::backend().chunkInfo ? sdk::backend().chunkInfo(cx, cz) : std::nullopt;
    if (!c || checkGenerated && c->state != 2) return false;
    return c->sections == (sdk::backend().maxHeight - sdk::backend().minHeight) / 16 && c->complete;
}

bool Minimap::buildTile(int cx, int cz) {
    for (int x : {0, 1}) for (int z : {0, 1}) if (!ready(cx + x, cz + z)) return false;
    const int bx = cx * 16 + 16, bz = cz * 16 + 16;
    const auto pixels = sdk::backend().mapColors ? sdk::backend().mapColors({bx, sdk::backend().maxHeight, bz}, {bx, 320, bz}, 32, 32) : std::nullopt;
    if (!pixels) return false;
    Tile& tile = tiles[key(cx, cz)];
    tile.time = sdk::clockMillis();
    sdk::draw::begin(sdk::draw::Quads, 4096);
    for (int x = 0; x < 32; ++x)
        for (int y = 0; y < 32; ++y) {
            const auto& c = (*pixels)[y * 32 + x];
            if (!c) continue;
            const float fx = float(x), fy = float(y);
            sdk::draw::color(*c);
            sdk::draw::vertex(fx, fy); sdk::draw::vertex(fx, fy + 1.0f); sdk::draw::vertex(fx + 1.0f, fy + 1.0f); sdk::draw::vertex(fx + 1.0f, fy);
        }
    sdk::draw::keep(tile.mesh);
    return true;
}

void Minimap::prepare() {
    const auto quad = [](sdk::Mesh& mesh, float from, float to, float uv) {
        if (mesh.ready) return;
        sdk::draw::begin(sdk::draw::Quads);
        sdk::draw::vertexUV(from, from, 0, 0, 0); sdk::draw::vertexUV(from, to, 0, 0, uv); sdk::draw::vertexUV(to, to, 0, uv, uv); sdk::draw::vertexUV(to, from, 0, uv, 0);
        sdk::draw::keep(mesh);
    };
    quad(background, 0, 1, 1);
    quad(icon, -0.5f, 0.5f, 0.25f);
}
