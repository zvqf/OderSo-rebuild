#include "Schematica.h"
#include <algorithm>
#include <cmath>
#include <format>
#include "../core/Memory.h"
#include "../sdk/Game.h"
#include <algorithm>
#include <cmath>
#include <format>
#include <stdexcept>
#include <array>
#include <chrono>

Schematica::Schematica() : HudModule(0, Category::Category0, XS("Renders a schematic file (beta)")) {
    addInt(XS("Opacity"), XS("Opacity of the schematic"), &opacity, 255, 0, 255);
    addBool(XS("Air"), XS("Shows an outline for blocks that are air instead of their supposed block"), &air, true);
    addColor(XS("Air color"), XS("Color of the air outline"), &airColor, Color{0.0f, 0.47058823704719543f, 0.843137264251709f, 0.3019607961177826f}, [this] { return air; });
    addBool(XS("Wrong"), XS("Shows an outline for blocks that have an incorrect block in their place"), &wrong, true);
    addColor(XS("Wrong color"), XS("Color of the wrong outline"), &wrongColor, Color{1.0f, 0.0f, 0.0f, 0.3019607961177826f}, [this] { return wrong; });
    addFloat(XS("Outline opacity"), XS("Opacity of the air and wrong blocks outline"), &outlineOpacity, 1.0f, 0.0f, 1.0f, [this] { return air || wrong; });
    addBool(XS("Overlay"), XS("Renders a colored overlay on the sides of air and wrong blocks"), &overlay, true, [this] { return air || wrong; });
    addBool(XS("Bounding box"), XS("Renders an outline around the whole schematic"), &boundingBox, true);
    addColor(XS("Box color"), XS("Color of the bounding box"), &boxColor, Color{1.0f, 1.0f, 1.0f, 1.0f}, [this] { return boundingBox; });
    addBool(XS("Block info"), XS("Shows the expected and the actual block you're looking at"), &blockInfo, true);
    addFloat(XS("Block info scale"), XS("Size of the block info display"), &blockInfoScale, 0.6499999761581421f, 0.5f, 1.5f, [this] { return blockInfo; });
    addBool(XS("Ignore air"), XS("Ignores blocks that are air in the schematic"), &ignoreAir, false, [this] { return wrong; });
    addBool(XS("Ignore liquids"), XS("Ignores blocks that are liquids (water, lava) in the schematic"), &ignoreLiquids, false, [this] { return wrong; });
    addBool(XS("Reset on load"), XS("Resets offsets and max sizes when loading a schematic file"), &resetOnLoad, true);
    addIntNoMax(XS("Offset X"), XS("X offset into the schematic"), &offsetX, 0, 0, 1);
    addIntNoMax(XS("Offset Y"), XS("Y offset into the schematic"), &offsetY, 0, 0, 1);
    addIntNoMax(XS("Offset Z"), XS("Z offset into the schematic"), &offsetZ, 0, 0, 1);
    addKeybind(XS("Decrease offset X"), XS("Key to decrease the X offset"), &decreaseOffsetX, 0);
    addKeybind(XS("Increase offset X"), XS("Key to increase the X offset"), &increaseOffsetX, 0);
    addKeybind(XS("Decrease offset Y"), XS("Key to decrease the Y offset"), &decreaseOffsetY, 0);
    addKeybind(XS("Increase offset Y"), XS("Key to increase the Y offset"), &increaseOffsetY, 0);
    addKeybind(XS("Decrease offset Z"), XS("Key to decrease the Z offset"), &decreaseOffsetZ, 0);
    addKeybind(XS("Increase offset Z"), XS("Key to increase the Z offset"), &increaseOffsetZ, 0);
    addIntNoMax(XS("Max width"), XS("Max width of the schematic shown"), &maxWidth, -1, 1, 1);
    addIntNoMax(XS("Max height"), XS("Max height of the schematic shown"), &maxHeight, -1, 1, 1);
    addIntNoMax(XS("Max length"), XS("Max length of the schematic shown"), &maxLength, -1, 1, 1);
    addInt(XS("X"), XS(""), &x, 0, -30000000, 30000000);
    addInt(XS("Y"), XS(""), &y, 0, -30000000, 30000000);
    addInt(XS("Z"), XS(""), &z, 0, -30000000, 30000000);
    addInt(XS("Rot"), XS(""), &rot, 0, 0, 270);
    addString(XS("Schematic file"), XS(""), &schematicFile, XS(""));
    for (Setting* s : settings) {
        if (s->name == XS("Offset X")) offsetXSetting = s;
        if (s->name == XS("Offset Y")) offsetYSetting = s;
        if (s->name == XS("Offset Z")) offsetZSetting = s;
        if (s->name == XS("Max width")) maxWidthSetting = s;
        if (s->name == XS("Max height")) maxHeightSetting = s;
        if (s->name == XS("Max length")) maxLengthSetting = s;
    }
}

// 0x1c2ef0
std::string Schematica::getName() {
    return XS("Schematica");
}

// 0x1c3060
std::string Schematica::getTranslationKey() {
    return XS("mod.schematica.name");
}

// 0x1c4430
void Schematica::onTick() {
    if (!sdk::getLocalPlayer() || !sdk::backend().hasLevel || !loaded.ready) return;
    if (!compared) {
        compared = true;
        pending.clear();
        for (int x = 0; x < loaded.width; ++x)
            for (int y = 0; y < loaded.height; ++y)
                for (int z = 0; z < loaded.length; ++z) {
                    const BlockPos local{x, y, z};
                    const sdk::BlockView* wanted = loaded.get(loaded.blocks, local);
                    const std::size_t i = std::size_t((y * loaded.length + z) * loaded.width + x);
                    if (i >= status.size()) continue;
                    if ((ignoreAir && (!wanted || !wanted->id)) || (ignoreLiquids && wanted && wanted->liquid)) { status[i] = Right; continue; }
                    const BlockPos at = toWorld(local);
                    if (const sdk::BlockView* actual = loadedBlock(at)) status[i] = compare(wanted, actual);
                    else { status[i] = Right; pending.push_back({at, local}); }
                }
        redrawAll = true;
    }
    for (const BlockPos& at : changed) {
        const BlockPos local = toLocal(at);
        toRedraw.push_back(local);
        if (const sdk::BlockView* actual = loadedBlock(at)) statusOf(local) = compare(loaded.get(loaded.blocks, local), actual);
        else { statusOf(local) = Right; pending.push_back({at, local}); }
    }
    changed.clear();
    if (status.empty()) return;
    std::erase_if(pending, [this](const Waiting& w) {            // 0x22bd40
        const sdk::BlockView* actual = loadedBlock(w.at);
        if (!actual) return false;
        statusOf(w.local) = compare(loaded.get(loaded.blocks, w.local), actual);
        toRedraw.push_back(w.local);
        return true;
    });
}

// 0x1d5070
void Schematica::onKeyEvent(int k, bool down, bool* cancel) {
    press(k, down, cancel);
}

// 0x1c31f0
void Schematica::onEnable() {
    shown = false;
    fileRead = false;
    rot = rot / 90 * 90;
    lastOpacity = opacity;
    status.clear();
    toRedraw.clear();
    redrawAll = true;
    lastOverlay = overlay;
    lastBoundingBox = boundingBox;
    lastBoxColor = boxColor;
    compared = false;
    pending.clear();
    lastAir = air;
    lastWrong = wrong;
    lastAirColor = airColor;
    lastWrongColor = wrongColor;
    lastIgnoreAir = ignoreAir;
    lastIgnoreLiquids = ignoreLiquids;
    lastOffsetX = offsetX;
    lastOffsetY = offsetY;
    lastOffsetZ = offsetZ;
    lastMaxWidth = maxWidth;
    lastMaxHeight = maxHeight;
    lastMaxLength = maxLength;
    boxChanged = true;
    if (schematicFile.empty()) {
        if (sdk::getLocalPlayer()) sdk::log("§cNo schematic file entered! Use the .schem command to set a schematic file");
    } else {
        if (sdk::pathExists(schematicFile)) return;
        if (sdk::getLocalPlayer()) sdk::log(std::format("§cNo schematic file at '{}' found!", schematicFile.substr(schematicFile.rfind(92) + 1)));   // 92: barre oblique inverse
    }
    if (enabled) disable();
}

// 0x1c4e90
void Schematica::onFrame() {
    if (sdk::getLocalPlayer()) return;
    fileRead = false;
    if (!loaded.ready) return;
    loaded = {};                                            // world left: the schematic is forgotten
    pending.clear();
    changed.clear();
    toRedraw.clear();
}

// 0x1c5430
void Schematica::onRenderLevel(void* ctx) {
    for (auto& r : retired) ++r.age;
    std::erase_if(retired, [](const Retired& r) { return r.age > 10; });
    const auto store = [](auto& last, const auto& now) { const bool same = last == now; last = now; return !same; };
    const auto storeColor = [](Color& last, const Color& now) { const bool same = last.r == now.r && last.g == now.g && last.b == now.b && last.a == now.a; last = now; return !same; };
    bool resized = store(lastOffsetX, offsetX);
    resized |= store(lastOffsetY, offsetY);
    resized |= store(lastOffsetZ, offsetZ);
    resized |= store(lastMaxWidth, maxWidth);
    resized |= store(lastMaxHeight, maxHeight);
    resized |= store(lastMaxLength, maxLength);
    bool rules = store(lastIgnoreAir, ignoreAir);
    rules |= store(lastIgnoreLiquids, ignoreLiquids);
    if (rules) compared = false;
    bool moved = store(lastX, Schematica::x);
    moved |= store(lastY, Schematica::y);
    moved |= store(lastZ, Schematica::z);
    moved |= store(lastRot, rot);
    if (moved) { compared = false; redrawAll = true; }
    const bool wasRead = fileRead;
    if (!wasRead || resized || lastOpacity != opacity) {
        shown = false;
        if ((!loaded.ready || !wasRead) && !openFile()) return;
        lastOpacity = opacity;
        if (!wasRead || resized) rebuild();
        redrawAll = fileRead = shown = true;
    } else if (!shown) return;
    
    bool recolored = store(lastAir, air) || resized;
    recolored |= store(lastWrong, wrong);
    recolored |= store(lastOverlay, overlay);
    recolored |= storeColor(lastAirColor, airColor);
    recolored |= storeColor(lastWrongColor, wrongColor);
    if (recolored) recolorAll = true;
    bool boxDirty = store(lastBoundingBox, boundingBox) || redrawAll;
    boxDirty |= storeColor(lastBoxColor, boxColor);
    if (boxDirty) {
        boxMesh.ready = false;
        sdk::draw::lines();
        if (boundingBox) drawBox();
        sdk::draw::keep(boxMesh);
    }
    if (redrawAll) {
        for (auto& chunk : chunks) chunk->rebuild = chunk->recolor = true;
        sortNeeded = true;
        hidden.resize(pieces.size());
        for (std::size_t i = 0; i < pieces.size(); ++i) hidden[i] = isHidden(int(i));
        portalsDirty = true;
        redrawAll = false;
        toRedraw.clear();
    }
    if (recolorAll) {
        for (auto& chunk : chunks) chunk->recolor = true;
        recolorAll = false;
    }
    const auto chunkAt = [this](int x, int y, int z) -> Chunk* {    // coordinates in the displayed part
        if (x < 0 || y < 0 || z < 0 || x >> 4 >= chunksX || y >> 4 >= chunksY || z >> 4 >= chunksZ) return nullptr;
        return chunks[(x >> 4) + ((z >> 4) + chunksZ * (y >> 4)) * chunksX].get();
    };
    for (const BlockPos& at : toRedraw) {
        const std::size_t cell = loaded.holds(at) ? std::size_t(rank(at)) : blockPiece.size();
        for (const auto* list : {&blockPiece, &liquidPiece}) {
            const int i = cell < list->size() ? (*list)[cell] : -1;
            if (i < 0) continue;
            hidden[i] = isHidden(i);
            if ((pieces[i].layer >= 1 && pieces[i].layer <= 4) || opacity != 255) sortNeeded = true;
        }
        const int x = at.x - offsetX, y = at.y - offsetY, z = at.z - offsetZ;
        for (int dx = -1; dx <= 1; ++dx)
            for (int dy = -1; dy <= 1; ++dy)
                for (int dz = -1; dz <= 1; ++dz)
                    if (Chunk* chunk = chunkAt(x + dx, y + dy, z + dz)) chunk->recolor = true;
        if (!portals.empty()) portalsDirty = true;
        if (Chunk* chunk = chunkAt(x, y, z)) chunk->rebuild = true;
    }
    toRedraw.clear();
    for (std::size_t i = 0; i < chunks.size(); ++i) {
        Chunk& chunk = *chunks[i];
        if (chunk.rebuild) {
            retire(chunk.solid);
            chunk.solid = std::make_unique<sdk::Baked>();
            if (opacity == 255) for (const int piece : chunk.pieces) {
                const Piece& p = pieces[piece];
                if (!hidden[piece] && (p.layer < 1 || p.layer > 4)) take(chunk.solid->geometry, p);
            }
            chunk.filled = !chunk.solid->geometry.at.empty();
            chunk.rebuild = false;
        }
        if (chunk.recolor) {
            chunk.recolor = false;
            const int column = int(i) / chunksX;
            const BlockPos from{offsetX + int(i) % chunksX * 16, offsetY + column / chunksZ * 16, offsetZ + column % chunksZ * 16};
            const auto end = [](int start, int offset, int limit, int size) { return std::min(start + 16, std::min(offset + limit, size)); };
            const BlockPos to{end(from.x, offsetX, maxWidth, loaded.width), end(from.y, offsetY, maxHeight, loaded.height), end(from.z, offsetZ, maxLength, loaded.length)};
            chunk.lines.ready = false;
            sdk::draw::lines();
            if (air || wrong) drawEdges(from, to);
            sdk::draw::keep(chunk.lines);
            chunk.faces.ready = false;
            sdk::draw::begin(sdk::draw::Triangles);
            if (overlay && (air || wrong)) drawFaces(from, to);
            sdk::draw::keep(chunk.faces);
        }
    }
    if (portalsDirty) {
        buildPortals();
        portalsDirty = false;
    }
    if (sorting.valid() && sorting.wait_for(std::chrono::seconds(0)) == std::future_status::ready) {
        retire(blended);
        blended = std::make_unique<sdk::Baked>(sorting.get());
    }
    if (sortNeeded && !sorting.valid()) startSort();
    
    const Vec3 cam = sdk::backend().cameraPosition;
    sdk::draw::tint({1, 1, 1, 1});
    sdk::draw::push();
    place(cam);
    for (const auto& chunk : chunks) if (chunk->filled) sdk::draw::geometry(*chunk->solid, false);
    if (blended) sdk::draw::geometry(*blended, true);
    if (portalMesh.ready && sdk::backend().endPortalTexture && sdk::backend().endPortalTexture()) sdk::draw::replayTextured(portalMesh, "mario/schematica_end_portal");
    sdk::draw::pop();
    drawEntities(cam);
    if (air || wrong || boundingBox) {
        sdk::draw::push();
        sdk::draw::scale(0.997f, 0.997f, 0.997f);          // slightly smaller than life: drawn in front of block faces
        place(cam);
        if (overlay) for (const auto& chunk : chunks) sdk::draw::replay(chunk->faces);
        sdk::draw::replay(boxMesh);
        sdk::draw::tint({1, 1, 1, outlineOpacity});
        for (const auto& chunk : chunks) sdk::draw::replay(chunk->lines);
        sdk::draw::pop();
    }
    sdk::draw::tint({1, 1, 1, 1});
}

// 0x1dc320
void Schematica::loadConfig(const Json& json) {
    Module::loadConfig(json);
    const std::string name = getDisplayName();
    if (!json.contains(name) || json.at(name).isNull()) return;
    const Json saved = json.at(name);
    if (saved.contains(XS("Info X")) && !saved.at(XS("Info X")).isNull()) HudModule::x = saved.at(XS("Info X")).number<float>();
    if (saved.contains(XS("Info Y")) && !saved.at(XS("Info Y")).isNull()) HudModule::y = saved.at(XS("Info Y")).number<float>();
}

// 0x1dd350
void Schematica::saveConfig(Json& json) {
    Module::saveConfig(json);                               // and not HudModule: "X" and "Y" are the schematic's position here
    Json& out = json[getDisplayName()];
    out[XS("Info X")] = HudModule::x;
    out[XS("Info Y")] = HudModule::y;
}

// 0x1d4e20
void Schematica::onReceivePacket(void* packet, bool* cancel) {
    if (sdk::getPacketId(packet) != 0x15 || !loaded.ready) return;   // UpdateBlock
    const BlockPos at = sdk::at<BlockPos>(packet, 0x30);
    if (contains(at)) changed.push_back(at);
}

// 0x1d5120
void Schematica::onMouseEvent(int button, bool down, bool* cancel) {
    press(translateMouseButton(button) - 100, down, cancel);
}

// 0x1d5220
void Schematica::onControllerEvent(int button, bool down, bool* cancel) {
    press(button - 50, down, cancel);
}

// 0x1d5300
void Schematica::resetSettings() {
    HudModule::resetSettings();
    // the max dimensions go back to -1 (no schematic loaded), limited to 1
    maxWidth = maxHeight = maxLength = -1;
    for (Setting* s : settings)
        if (s->value == &maxWidth || s->value == &maxHeight || s->value == &maxLength) s->max = 1;
    if (enabled) disable();
}

// 0x1dacf0
void Schematica::render() {
    const auto lines = infoLines();
    if (lines.empty()) infoSize = {0, 0};
    else drawInfo(lines);
}

// 0x1dae40
void Schematica::renderInEditor(bool selected) {
    auto lines = infoLines();
    if (lines.empty()) lines = {"§c§lWrong block", "§fSchematic", "§aminecraft:stone", "", "§fClient", "§aminecraft:dirt"};
    drawInfo(lines);
    if (selected) drawEditorOverlay();
}

// 0x1dda70
Vec2 Schematica::getSize() {
    return infoSize;
}

void Schematica::press(int k, bool down, bool* cancel) {
    if (!down || !sdk::isInGameScreen()) return;
    if (k == decreaseOffsetX) shift(offsetX, offsetXSetting, -1);
    else if (k == increaseOffsetX) shift(offsetX, offsetXSetting, 1);
    else if (k == decreaseOffsetY) shift(offsetY, offsetYSetting, -1);
    else if (k == increaseOffsetY) shift(offsetY, offsetYSetting, 1);
    else if (k == decreaseOffsetZ) shift(offsetZ, offsetZSetting, -1);
    else if (k == increaseOffsetZ) shift(offsetZ, offsetZSetting, 1);
    else return;
    *cancel = true;
}

void Schematica::shift(int& offset, Setting* s, int delta) {
    offset += delta;
    s->noMaximum = false;                                   // the maximum matters here
    s->clamp();
    s->noMaximum = true;
}

bool Schematica::contains(BlockPos at) const {
    const int baseX = Schematica::x - (Schematica::x < 0) + (rot == 270 || rot == 180), baseZ = Schematica::z - (Schematica::z < 0) + (rot == 90 || rot == 180);
    int dx = loaded.width, dz = loaded.length;
    if (rot == 90) { dx = loaded.length; dz = -loaded.width; }
    else if (rot == 180) { dx = -dx; dz = -dz; }
    else if (rot == 270) { dx = -loaded.length; dz = loaded.width; }
    const auto inside = [](int v, int from, int size) { return v >= std::min(from, from + size) && v < std::max(from, from + size); };
    return inside(at.x, baseX, dx) && at.y >= Schematica::y && at.y < Schematica::y + loaded.height && inside(at.z, baseZ, dz);
}

BlockPos Schematica::toLocal(BlockPos at) const {
    const int dx = at.x - Schematica::x + (Schematica::x < 0), dy = at.y - Schematica::y, dz = at.z - Schematica::z + (Schematica::z < 0);
    if (rot == 90) return {-dz, dy, dx};
    if (rot == 180) return {-dx, dy, -dz};
    if (rot == 270) return {dz, dy, -dx};
    return {dx, dy, dz};
}

BlockPos Schematica::toWorld(BlockPos local) const {
    const int baseX = Schematica::x - (Schematica::x < 0), baseZ = Schematica::z - (Schematica::z < 0);
    int dx = local.x, dz = local.z;
    if (rot == 90) { dx = local.z; dz = -local.x; }
    else if (rot == 180) { dx = -local.x; dz = -local.z; }
    else if (rot == 270) { dx = -local.z; dz = local.x; }
    return {baseX + dx, Schematica::y + local.y, baseZ + dz};
}

std::uint8_t& Schematica::statusOf(BlockPos local) {
    const bool inside = local.x >= 0 && local.y >= 0 && local.z >= 0 && local.x < loaded.width && local.y < loaded.height && local.z < loaded.length;
    return status.at(inside ? std::size_t((local.y * loaded.length + local.z) * loaded.width + local.x) : status.size());
}

std::uint8_t Schematica::compare(const sdk::BlockView* expected, const sdk::BlockView* actual) {
    if (expected && actual && expected->id && actual->liquid && !expected->liquid) return Missing;
    const int id = actual ? actual->id : 0, wanted = expected ? expected->id : 0;
    if (!id && wanted) return Missing;
    return id != wanted || (actual ? actual->data : 0) != (expected ? expected->data : 0) ? Wrong : Right;
}

const sdk::BlockView* Schematica::loadedBlock(BlockPos at) {
    const auto& world = sdk::backend();
    if (!sdk::getLocalPlayer() || !world.chunkLoaded || !world.worldBlock || !world.chunkLoaded(at)) return nullptr;
    const sdk::BlockView* b = world.worldBlock(at);
    return b && b->material != 0x15 ? b : nullptr;
}

bool Schematica::inWindow(BlockPos at) const {
    const BlockPos p = toLocal(at);
    const auto in = [](int v, int from, int size, int limit) { return v >= from && v < std::min(from + size, limit); };
    return in(p.x, offsetX, maxWidth, loaded.width) && in(p.y, offsetY, maxHeight, loaded.height) && in(p.z, offsetZ, maxLength, loaded.length);
}

const sdk::BlockView* Schematica::expectedAt(BlockPos at) const {
    if (!loaded.ready || !contains(at)) return nullptr;
    const BlockPos p = toLocal(at);
    const sdk::BlockView* b = loaded.get(loaded.blocks, p);
    const auto in = [](int v, int from, int size) { return v >= from && v < from + size; };
    const auto named = [](const std::string& name) { return sdk::backend().blockNamed ? sdk::backend().blockNamed(name) : nullptr; };
    if (!in(p.x, offsetX, maxWidth) || !in(p.y, offsetY, maxHeight) || !in(p.z, offsetZ, maxLength)) {   // outside the displayed part: only doors remain
        if (b && b->shortName.ends_with("door") && !b->shortName.ends_with("trapdoor")) return b;
        return named("minecraft:air");
    }
    return b && b->shortName == "bubble_column" ? named("minecraft:water") : b;
}

const sdk::BlockView* Schematica::expectedLiquid(BlockPos at) const {
    if (!loaded.ready || !contains(at)) return nullptr;
    const BlockPos p = toLocal(at);
    const auto in = [](int v, int from, int size) { return v >= from && v < from + size; };
    return in(p.x, offsetX, maxWidth) && in(p.y, offsetY, maxHeight) && in(p.z, offsetZ, maxLength) ? loaded.get(loaded.liquids, p) : nullptr;
}

std::optional<BlockPos> Schematica::pick() const {
    const auto& world = sdk::backend();
    if (!sdk::getLocalPlayer() || !world.worldBlock) return {};
    const Vec3 eye = world.cameraPosition;
    const float pitch = world.playerRotation.x * 0.017453292f, yaw = world.playerRotation.y * 0.017453292f;
    const float dz = std::cos(pitch) * std::cos(yaw), down = std::sin(pitch), dx = std::cos(pitch) * -std::sin(yaw);
    BlockPos at{int(std::floor(eye.x)), int(std::floor(eye.y)), int(std::floor(eye.z))};
    constexpr float never = 3.4028235e+38f;
    const float stepX = dx != 0 ? std::abs(1.0f / dx) : never, stepY = down != 0 ? std::abs(-1.0f / down) : never, stepZ = dz != 0 ? std::abs(1.0f / dz) : never;
    float nextX = dx != 0 ? stepX * (dx > 0 ? float(at.x + 1) - eye.x : eye.x - float(at.x)) : never;
    float nextY = down != 0 ? stepY * (down < 0 ? float(at.y + 1) - eye.y : eye.y - float(at.y)) : never;
    float nextZ = dz != 0 ? stepZ * (dz > 0 ? float(at.z + 1) - eye.z : eye.z - float(at.z)) : never;
    for (float distance = 0; distance <= 8.0f;) {
        const sdk::BlockView* b = world.worldBlock(at);
        const bool empty = !b || !b->id, through = empty || b->liquid;
        bool same = !inWindow(at) && through;
        if (inWindow(at)) {
            const sdk::BlockView* wanted = expectedAt(at);
            const bool nothing = !wanted || !wanted->id;
            same = nothing ? empty : !empty && b->liquid && wanted->liquid && wanted->material == b->material;
        }
        if (!same) return at;
        if (nextX < nextY && nextX < nextZ) { distance = nextX; nextX += stepX; at.x += dx > 0 ? 1 : -1; }
        else if (nextZ <= nextY) { distance = nextZ; nextZ += stepZ; at.z += dz > 0 ? 1 : -1; }
        else { distance = nextY; nextY += stepY; at.y += down < 0 ? 1 : -1; }
    }
    return {};
}

void Schematica::describe(std::vector<std::string>& lines, const std::string& title, const sdk::BlockView& b, const States& states, const States& others) {
    lines.push_back("§f" + title);
    lines.push_back("§a" + b.name);
    for (const auto& [key, value] : states) {
        const auto other = std::find_if(others.begin(), others.end(), [&](const auto& s) { return s.first == key; });
        const char* keyColor = other != others.end() && other->second != value ? "§6" : "§7";
        const char* valueColor = value == "true" ? "§a" : value == "false" ? "§c" : "§e";
        lines.push_back(std::string(keyColor) + key + ": " + valueColor + value);
    }
}

std::vector<std::string> Schematica::infoLines() const {
    if (!blockInfo || !shown || !loaded.ready || !sdk::getLocalPlayer() || sdk::screenName() != "hud_screen") return {};
    const auto at = pick();
    if (!at || !inWindow(*at)) return {};
    const auto& world = sdk::backend();
    const sdk::BlockView *wanted = expectedAt(*at), *actual = world.worldBlock(*at);
    if (wanted && !wanted->id) wanted = nullptr;
    if (actual && (!actual->id || (wanted && actual->liquid && !wanted->liquid))) actual = nullptr;   // a block to place in water is simply missing
    if (!wanted && !actual) return {};
    const auto water = [](const sdk::BlockView* b) { return b && (b->name == "minecraft:water" || b->name == "minecraft:flowing_water"); };
    States wantedStates = wanted ? wanted->states : States{}, actualStates = actual ? actual->states : States{};
    const bool wantedWet = wanted && water(expectedLiquid(*at)), actualWet = actual && !water(actual) && world.worldLiquid && water(world.worldLiquid(*at));
    if (wantedWet || actualWet) {
        if (wanted) wantedStates.emplace_back("waterlogged", wantedWet ? "true" : "false");
        if (actual) actualStates.emplace_back("waterlogged", actualWet ? "true" : "false");
    }
    std::vector<std::string> lines;
    if (!actual) {
        lines.push_back("§e§lMissing");
        describe(lines, "Schematic", *wanted, wantedStates, wantedStates);
    } else if (!wanted) {
        lines.push_back("§c§lExtra");
        describe(lines, "Client", *actual, actualStates, actualStates);
    } else if (wanted->id == actual->id && wanted->data == actual->data && wantedWet == actualWet) {
        lines.push_back("§a§lCorrect");
        describe(lines, "Block", *actual, actualStates, actualStates);
    } else {
        lines.push_back(wanted->id == actual->id ? "§c§lWrong state" : "§c§lWrong block");
        describe(lines, "Schematic", *wanted, wantedStates, actualStates);
        lines.emplace_back();
        describe(lines, "Client", *actual, actualStates, wantedStates);
    }
    return lines;
}

void Schematica::drawInfo(const std::vector<std::string>& lines) {
    const float scale = blockInfoScale, step = sdk::getTextHeight(scale, 2) + scale;
    float width = 0;
    for (const auto& line : lines) width = std::max(width, sdk::getTextWidth(line, scale, 2));
    infoSize = {scale * 6 + width, float(lines.size()) * step + scale * 5};
    if (HudModule::x == -1 && HudModule::y == -1) { HudModule::x = 2; HudModule::y = 41; }
    sdk::draw::begin(sdk::draw::Quads);
    const Vec2 from{HudModule::x, HudModule::y}, to{from.x + infoSize.x, from.y + infoSize.y};
    sdk::draw::color({0, 0, 0, 1}, 0.5f);
    sdk::draw::vertex(from.x, to.y);
    sdk::draw::vertex(to.x, to.y);
    sdk::draw::vertex(to.x, from.y);
    sdk::draw::vertex(from.x, from.y);
    sdk::draw::end();
    float line = from.y + scale * 3;
    for (const auto& text : lines) {
        sdk::drawText({from.x + scale * 3, line}, text, {1, 1, 1, 1}, scale, 2, true);
        line += step;
    }
}

bool Schematica::openFile() {
    if (schematicFile.empty() || !sdk::pathExists(schematicFile)) {
        sdk::log("§cNo schematic file entered or invalid path");
        if (enabled) disable();
        return false;
    }
    auto file = sdk::backend().loadSchematic ? sdk::backend().loadSchematic(schematicFile) : std::nullopt;
    loaded = file ? std::move(*file) : Loaded{};
    if (!loaded.ready) {
        fileRead = true;
        if (sdk::getLocalPlayer()) sdk::log("§cInvalid schematic file '" + schematicFile.substr(schematicFile.rfind(92) + 1) + "'");   // 92: barre oblique inverse
        if (enabled) disable();
        return false;
    }
    const auto fit = [this](int& offset, int& limit, Setting* offsetSetting, Setting* limitSetting, int size) {
        const int* highest = std::get_if<int>(&limitSetting->max);
        if (resetOnLoad && !boxChanged) { offset = 0; limit = std::min(size, 64); }
        else if (limit == -1 || (highest && *highest == limit)) limit = std::min(size, 64);
        offsetSetting->max = size - 1;
        limitSetting->max = size;
    };
    fit(offsetX, maxWidth, offsetXSetting, maxWidthSetting, loaded.width);
    fit(offsetY, maxHeight, offsetYSetting, maxHeightSetting, loaded.height);
    fit(offsetZ, maxLength, offsetZSetting, maxLengthSetting, loaded.length);
    boxChanged = false;
    for (Setting* s : {offsetXSetting, offsetYSetting, offsetZSetting, maxWidthSetting, maxHeightSetting, maxLengthSetting}) {
        s->noMaximum = false;                          // the limits are only used here, not in the menu
        s->clamp();
        s->noMaximum = true;
    }
    status.assign(std::size_t(loaded.width) * loaded.height * loaded.length, Right);
    compared = false;
    return true;
}

void Schematica::retire(std::unique_ptr<sdk::Baked>& mesh) {
    if (mesh) retired.push_back({std::move(mesh), 0});
}

int Schematica::rank(BlockPos at) const {
    return (at.y * loaded.length + at.z) * loaded.width + at.x;
}

int Schematica::sideOf(const Vec3* quad, BlockPos at, bool& full) {
    const float origin[3] = {float(at.x), float(at.y), float(at.z)};
    float low[3], high[3];
    for (int k = 0; k < 3; ++k) {
        const auto value = [&](int i) { return (&quad[i].x)[k]; };
        low[k] = std::min({value(0), value(1), value(2), value(3)});
        high[k] = std::max({value(0), value(1), value(2), value(3)});
    }
    int axis = 0;
    while (axis < 3 && high[axis] - low[axis] > 0.001f) ++axis;
    if (axis == 3) return -1;
    const bool lower = std::abs(low[axis] - origin[axis]) <= 0.001f, upper = std::abs(low[axis] - (origin[axis] + 1)) <= 0.001f;
    if (!lower && !upper) return -1;
    full = true;
    for (int k = 0; k < 3; ++k) if (k != axis && (std::abs(low[k] - origin[k]) > 0.001f || std::abs(high[k] - (origin[k] + 1)) > 0.001f)) full = false;
    return axis * 2 + !lower;
}

void Schematica::adjustPane(sdk::Geometry& part, BlockPos at) {
    const std::size_t count = part.at.size();
    if (count < 4 || part.uv.size() < count) return;
    const float x0 = float(at.x), z0 = float(at.z);
    const auto central = [&](std::size_t q) {
        for (std::size_t i = q; i < q + 4; ++i) {
            const float px = part.at[i].x - x0, pz = part.at[i].z - z0;
            if (px < 0.4f || px > 0.6f || pz < 0.4f || pz > 0.6f) return false;
        }
        return true;
    };
    const auto flat = [&](std::size_t q, float Vec3::* k) {
        for (std::size_t i = q + 1; i < q + 4; ++i) if (std::abs(part.at[i].*k - part.at[q].*k) > 1e-4f) return false;
        return true;
    };
    struct Range { float u0, u1, v0, v1; };
    const auto range = [&](std::size_t q) {
        Range r{part.uv[q].x, part.uv[q].x, part.uv[q].y, part.uv[q].y};
        for (std::size_t i = q + 1; i < q + 4; ++i) {
            r.u0 = std::min(r.u0, part.uv[i].x); r.u1 = std::max(r.u1, part.uv[i].x);
            r.v0 = std::min(r.v0, part.uv[i].y); r.v1 = std::max(r.v1, part.uv[i].y);
        }
        return r;
    };
    std::size_t cap = 0;
    while (cap + 4 <= count && !(central(cap) && flat(cap, &Vec3::y))) cap += 4;
    if (cap + 4 > count) return;
    const Range edge = range(cap);
    for (std::size_t q = 0; q + 4 <= count; q += 4) {
        if (!central(q) || flat(q, &Vec3::y)) continue;
        bool joined = false;                            // a sign comes on this side: leave it alone
        for (const auto k : {&Vec3::x, &Vec3::z}) {
            if (joined || !flat(q, k)) continue;
            for (std::size_t o = 0; o + 4 <= count && !joined; o += 4)
                joined = !central(o) && !flat(o, &Vec3::y) && flat(o, k) && std::abs(part.at[o].*k - part.at[q].*k) <= 1e-4f;
        }
        if (joined) continue;
        const Range own = range(q);
        for (std::size_t i = q; i < q + 4; ++i) {
            part.uv[i] = {part.uv[i].x == own.u0 ? edge.u0 : edge.u1, part.uv[i].y == own.v0 ? edge.v0 : edge.v1};
            if (i < part.color.size()) part.color[i] = (part.color[i] & 0xffffff) | std::uint32_t(float(part.color[i] >> 24) * 0.35f) << 24;
        }
    }
}

void Schematica::adjustMoss(sdk::Geometry& part, BlockPos at) {
    for (std::size_t q = 0; q + 4 <= part.at.size(); q += 4)
        for (const auto k : {&Vec3::x, &Vec3::z}) {
            const float edge = part.at[q].*k, inside = edge - float(k == &Vec3::x ? at.x : at.z);
            bool flat = true;
            for (std::size_t i = q + 1; i < q + 4; ++i) flat = flat && std::abs(part.at[i].*k - edge) <= 1e-4f;
            const float push = inside < 0.02f ? 0.01f : inside > 0.98f ? -0.01f : 0.0f;
            if (flat && push != 0) for (std::size_t i = q; i < q + 4; ++i) part.at[i].*k += push;
        }
}

void Schematica::append(sdk::Geometry& part, const sdk::BlockView& block, BlockPos local, BlockPos at, bool liquid) {
    if (block.shortName.ends_with("glass_pane")) adjustPane(part, at);
    if (block.shortName == "frame" || block.shortName == "glow_frame") {   // 0x1de910: in front of the wall, so as not to blend with it
        static constexpr Vec3 push[6] = {{0, -0.002f, 0}, {0, 0.002f, 0}, {0, 0, -0.002f}, {0, 0, 0.002f}, {-0.002f, 0, 0}, {0.002f, 0, 0}};
        const auto facing = std::find_if(block.states.begin(), block.states.end(), [](const auto& s) { return s.first == "facing_direction"; });
        const int side = facing == block.states.end() ? 0 : std::atoi(facing->second.c_str());
        if (!block.states.empty() && side >= 0 && side < 6) for (Vec3& p : part.at) p = {p.x + push[side].x, p.y + push[side].y, p.z + push[side].z};
    }
    if (block.shortName == "redstone_wire") {
        const Vec3 center{float(at.x) + 0.5f, float(at.y) + 0.5f, float(at.z) + 0.5f};
        for (Vec3& p : part.at) p = {(p.x - center.x) * 0.996f + center.x, (p.y - center.y) * 0.996f + center.y, (p.z - center.z) * 0.996f + center.z};
    }
    if (block.shortName == "pale_moss_carpet") adjustMoss(part, at);
    const std::size_t first = geometry.at.size(), count = part.at.size();
    for (const Vec3& p : part.at) geometry.at.push_back({float(local.x) + p.x - float(at.x), float(local.y) + p.y - float(at.y), float(local.z) + p.z - float(at.z)});
    const auto copy = [](auto& to, const auto& from) { to.insert(to.end(), from.begin(), from.end()); };
    copy(geometry.color, part.color);
    copy(geometry.extra, part.extra);
    copy(geometry.uv, part.uv);
    copy(geometry.uv2, part.uv2);
    if (block.layer <= 10 && (0x581 >> block.layer & 1)) {         // single-sided layers: we add the back
        const auto back = [](auto& list, std::size_t i) { if (i < list.size()) { const auto value = list[i]; list.push_back(value); } };
        for (std::size_t q = 0; q + 4 <= count; q += 4)
            for (const std::size_t i : {0, 3, 2, 1}) {
                back(geometry.at, first + q + i);
                back(geometry.color, first + q + i);
                back(geometry.extra, first + q + i);
                back(geometry.uv, first + q + i);
                back(geometry.uv2, first + q + i);
            }
    }
    const std::size_t total = geometry.at.size();
    geometry.color.resize(total, 0xffffffff);
    geometry.extra.resize(total);
    geometry.uv.resize(total);
    geometry.uv2.resize(total);
    const int piece = int(pieces.size());
    pieces.push_back({first, total - first, local, block.layer});
    (liquid ? liquidPiece : blockPiece)[rank(local)] = piece;
    if (block.layer == 13) { portals.push_back(piece); return; }
    drawn.push_back(piece);
    const int cx = (local.x - offsetX) >> 4, cy = (local.y - offsetY) >> 4, cz = (local.z - offsetZ) >> 4;
    if (cx >= 0 && cy >= 0 && cz >= 0 && cx < chunksX && cy < chunksY && cz < chunksZ) chunks[cx + (cz + chunksZ * cy) * chunksX]->pieces.push_back(piece);
}

void Schematica::cullHidden() {
    std::vector<std::uint8_t> covers(pieces.size());
    for (std::size_t i = 0; i < pieces.size(); ++i) {
        const Piece& p = pieces[i];
        if (p.layer != 9 && p.layer != 5) continue;
        for (std::size_t q = p.first; q + 4 <= p.first + p.count; q += 4) {
            bool full = false;
            const int side = sideOf(&geometry.at[q], p.at, full);
            if (side >= 0 && full) covers[i] |= std::uint8_t(1 << side);
        }
    }
    sdk::Geometry kept;
    const auto move = [&](std::size_t i) {
        kept.at.push_back(geometry.at[i]);
        kept.color.push_back(geometry.color[i]);
        kept.extra.push_back(geometry.extra[i]);
        kept.uv.push_back(geometry.uv[i]);
        kept.uv2.push_back(geometry.uv2[i]);
    };
    for (Piece& p : pieces) {
        const std::size_t first = kept.at.size();
        std::size_t q = p.first;
        for (; q + 4 <= p.first + p.count; q += 4) {
            bool full = false;
            const int side = sideOf(&geometry.at[q], p.at, full);
            if (side >= 0) {
                BlockPos next = p.at;
                (side < 2 ? next.x : side < 4 ? next.y : next.z) += side & 1 ? 1 : -1;
                if (loaded.holds(next)) {
                    const std::size_t i = std::size_t(rank(next));
                    const int other = i < status.size() && i < blockPiece.size() ? blockPiece[i] : -1;
                    if (other >= 0 && covers[other] >> (side ^ 1) & 1) continue;
                }
            }
            for (std::size_t i = q; i < q + 4; ++i) move(i);
        }
        for (; q < p.first + p.count; ++q) move(q);
        p.first = first;
        p.count = kept.at.size() - first;
    }
    geometry = std::move(kept);
}

void Schematica::rebuild() {
    if (sorting.valid()) sorting.get();
    drawn.clear();
    pieces.clear();
    geometry = {};
    portals.clear();
    const std::size_t cells = std::size_t(loaded.width) * loaded.height * loaded.length;
    blockPiece.assign(cells, -1);
    liquidPiece.assign(cells, -1);
    const auto span = [](int offset, int limit, int size) { return (std::max(std::min(offset + limit, size) - offset, 0) + 15) >> 4; };
    chunksX = span(offsetX, maxWidth, loaded.width);
    chunksY = span(offsetY, maxHeight, loaded.height);
    chunksZ = span(offsetZ, maxLength, loaded.length);
    const std::size_t wantedChunks = std::size_t(chunksX) * chunksY * chunksZ;
    for (std::size_t i = wantedChunks; i < chunks.size(); ++i) retire(chunks[i]->solid);
    chunks.resize(wantedChunks);
    for (auto& chunk : chunks) {
        if (!chunk) chunk = std::make_unique<Chunk>();
        chunk->pieces.clear();
    }
    const auto& game = sdk::backend();
    const auto state = [](const sdk::BlockView& b, const char* key) {
        const auto i = std::find_if(b.states.begin(), b.states.end(), [key](const auto& s) { return s.first == key; });
        return i == b.states.end() ? std::string() : i->second;
    };
    if (!game.tessellate) return;
    for (int x = offsetX; x < std::min(offsetX + maxWidth, int(loaded.width)); ++x)
        for (int y = offsetY; y < std::min(offsetY + maxHeight, int(loaded.height)); ++y)
            for (int z = offsetZ; z < std::min(offsetZ + maxLength, int(loaded.length)); ++z) {
                const BlockPos local{x, y, z}, at{x + Schematica::x - (Schematica::x < 0), y + Schematica::y, z + Schematica::z - (Schematica::z < 0)};
                const sdk::BlockView* block = loaded.get(loaded.blocks, local);
                if (!block) continue;
                if (block->shortName == "bubble_column" && game.blockNamed) block = game.blockNamed("minecraft:water");
                sdk::Tessellation what{block, at, block->shortName == "slime" ? 3 : int(block->layer)};
                const sdk::BlockEntity* entity = loaded.entity(local);
                if (block->shortName == "flower_pot" && entity) what.plant = entity->plant;
                if (block->shortName == "cauldron" && std::atoi(state(*block, "fill_level").c_str()) > 0) {
                    const std::string liquid = state(*block, "cauldron_liquid");
                    if (liquid == "lava") what.fluid = {6, 5, {1, 1, 1, 1}};
                    else if (liquid == "powder_snow") what.fluid = {7, 5, {1, 1, 1, 1}};
                    else {
                        what.fluid = {5, 3, {0.2f, 0.32f, 0.35f, 0.75f}};
                        if (entity && entity->potion) what.fluid = {4, 3, *entity->potion};
                        else if (entity && entity->dye) what.fluid = {4, 3, {float(*entity->dye >> 16 & 255) / 255.0f, float(*entity->dye >> 8 & 255) / 255.0f, float(*entity->dye & 255) / 255.0f, 1}};
                    }
                }
                what.model = block->customShape && block->name != "minecraft:flower_pot" && block->name != "minecraft:snow_layer";
                sdk::Geometry part;
                game.tessellate(what, part);
                if (what.fluid && what.fluid->layer != what.layer) {   // the cauldron's content is drawn in another layer
                    what.layer = what.fluid->layer;
                    game.tessellate(what, part);
                }
                append(part, *block, local, at, false);
                const sdk::BlockView* liquid = loaded.get(loaded.liquids, local);
                if (!liquid || !liquid->id) continue;
                sdk::Geometry wet;
                game.tessellate({liquid, at, int(liquid->layer)}, wet);
                append(wet, *liquid, local, at, true);
            }
    cullHidden();
}

bool Schematica::isHidden(int piece) const {
    const Piece& p = pieces[piece];
    const sdk::BlockView* actual = loadedBlock(toWorld(p.at));
    if (!actual || !actual->id) return false;
    const sdk::BlockView* wanted = loaded.get(loaded.blocks, p.at);
    return !(blockPiece[rank(p.at)] == piece && wanted && wanted->id && actual->liquid && !wanted->liquid);
}

std::uint8_t Schematica::marked(BlockPos at) const {
    const auto in = [](int v, int from, int size, int limit) { return v >= from && v < std::min(from + size, limit); };
    if (!in(at.x, offsetX, maxWidth, loaded.width) || !in(at.y, offsetY, maxHeight, loaded.height) || !in(at.z, offsetZ, maxLength, loaded.length)) return 0;
    const std::size_t i = std::size_t(rank(at));
    const std::uint8_t s = i < status.size() ? status[i] : std::uint8_t(0);
    return (s == Missing && air) || (s == Wrong && wrong) ? s : std::uint8_t(0);
}

void Schematica::drawEdges(BlockPos from, BlockPos to) const {
    for (int x = from.x; x < to.x; ++x)
        for (int y = from.y; y < to.y; ++y)
            for (int z = from.z; z < to.z; ++z) {
                const std::uint8_t own = marked({x, y, z});
                if (!own) continue;
                for (int axis = 0; axis < 3; ++axis) {
                    const int u = (axis + 1) % 3, v = (axis + 2) % 3;
                    for (int edge = 0; edge < 4; ++edge) {
                        // of the four blocks sharing this edge, only one draws it: the first with the most serious state
                        std::uint8_t worst = 0;
                        int who = 0;
                        for (int c = 0; c < 4; ++c) {
                            int cell[3] = {x, y, z};
                            cell[u] += (c & 1) + (edge & 1) - 1;
                            cell[v] += (c >> 1) + (edge >> 1) - 1;
                            const std::uint8_t s = marked({cell[0], cell[1], cell[2]});
                            if (s > worst) { worst = s; who = c; }
                        }
                        if (worst != own || (who ^ edge) != 3) continue;
                        float a[3] = {float(x), float(y), float(z)};
                        a[u] += float(edge & 1);
                        a[v] += float(edge >> 1);
                        float b[3] = {a[0], a[1], a[2]};
                        b[axis] += 1;
                        sdk::draw::color(own == Missing ? airColor : wrongColor, 1.0f);
                        sdk::draw::vertex(a[0], a[1], a[2]);
                        sdk::draw::vertex(b[0], b[1], b[2]);
                    }
                }
            }
}

void Schematica::drawFaces(BlockPos from, BlockPos to) const {
    static constexpr BlockPos sides[6] = {{0, -1, 0}, {0, 1, 0}, {0, 0, -1}, {0, 0, 1}, {-1, 0, 0}, {1, 0, 0}};
    static constexpr float low = -0.002f, high = 1.002f;
    static constexpr Vec3 corners[6][4] = {
        {{0, low, 0}, {1, low, 0}, {0, low, 1}, {1, low, 1}}, {{0, high, 0}, {0, high, 1}, {1, high, 0}, {1, high, 1}},
        {{1, 1, low}, {1, 0, low}, {0, 1, low}, {0, 0, low}}, {{0, 1, high}, {0, 0, high}, {1, 1, high}, {1, 0, high}},
        {{low, 1, 0}, {low, 0, 0}, {low, 1, 1}, {low, 0, 1}}, {{high, 1, 1}, {high, 0, 1}, {high, 1, 0}, {high, 0, 0}}};
    for (int x = from.x; x < to.x; ++x)
        for (int y = from.y; y < to.y; ++y)
            for (int z = from.z; z < to.z; ++z) {
                const std::uint8_t own = marked({x, y, z});
                if (!own) continue;
                sdk::draw::color(own == Missing ? airColor : wrongColor);
                for (int side = 0; side < 6; ++side) {
                    if (marked({x + sides[side].x, y + sides[side].y, z + sides[side].z}) == own) continue;
                    for (const int i : {0, 1, 2, 1, 3, 2}) sdk::draw::vertex(float(x) + corners[side][i].x, float(y) + corners[side][i].y, float(z) + corners[side][i].z);
                }
            }
}

void Schematica::drawBox() {
    const float e = -0.01f, X = float(loaded.width) + 0.01f, Y = float(loaded.height) + 0.01f, Z = float(loaded.length) + 0.01f;
    sdk::draw::color(boxColor);
    for (const Vec3& p : std::initializer_list<Vec3>{{e, e, e}, {X, e, e}, {X, e, e}, {X, e, Z}, {X, e, Z}, {e, e, Z}, {e, e, Z}, {e, e, e}, {e, Y, e}, {X, Y, e}, {X, Y, e}, {X, Y, Z},
            {X, Y, Z}, {e, Y, Z}, {e, Y, Z}, {e, Y, e}, {e, e, e}, {e, Y, e}, {X, e, e}, {X, Y, e}, {X, e, Z}, {X, Y, Z}, {e, e, Z}, {e, Y, Z}}) sdk::draw::vertex(p.x, p.y, p.z);
}

void Schematica::take(sdk::Geometry& to, const Piece& p) const {
    const auto copy = [&p](auto& list, const auto& from) { list.insert(list.end(), from.begin() + p.first, from.begin() + p.first + p.count); };
    copy(to.at, geometry.at);
    copy(to.color, geometry.color);
    copy(to.extra, geometry.extra);
    copy(to.uv, geometry.uv);
    copy(to.uv2, geometry.uv2);
}

void Schematica::buildPortals() {
    portalMesh.ready = false;
    sdk::Geometry all;
    for (const int i : portals) if (!isHidden(i)) take(all, pieces[i]);
    if (all.at.empty()) return;
    sdk::draw::begin(sdk::draw::Quads);
    for (std::size_t i = 0; i < all.at.size(); ++i) {
        if (all.color[i] >> 24 != 255) continue;
        const Vec3& p = all.at[i];
        const auto facing = [c = all.color[i]](int shift) { return std::abs(float(c >> shift & 255) / 127.5f - 1.0f) > 0.5f; };
        const Vec2 uv = facing(8) ? Vec2{p.x, p.z} : facing(0) ? Vec2{p.z, p.y} : Vec2{p.x, p.y};   // here the color holds the normal
        sdk::draw::colorRGBA(1, 1, 1, float(opacity) / 255.0f);
        sdk::draw::vertexUV(p.x, p.y, p.z, uv.x * 0.0625f, uv.y * 0.0625f);
    }
    sdk::draw::keep(portalMesh);
}

void Schematica::startSort() {
    struct Range { bool blended; std::size_t count, first; };
    std::vector<Range> ranges;
    for (const int i : drawn) {
        const Piece& p = pieces[i];
        const bool blendedLayer = p.layer >= 1 && p.layer <= 4;
        if (hidden[i] || (!blendedLayer && opacity == 255)) continue;
        if (!ranges.empty() && ranges.back().blended == blendedLayer && ranges.back().first + ranges.back().count == p.first) ranges.back().count += p.count;
        else ranges.push_back({blendedLayer, p.count, p.first});
    }
    sortNeeded = false;
    sorting = std::async(std::launch::async, [this, ranges = std::move(ranges), alpha = opacity] {
        sdk::Geometry out;
        for (const Range& r : ranges) {
            const std::size_t first = out.color.size();
            take(out, {r.first, r.count});
            for (std::size_t i = first; i < out.color.size(); ++i) {
                const float a = r.blended ? float(alpha) * float(out.color[i] >> 24) / 255.0f : float(alpha);
                out.color[i] = (out.color[i] & 0xffffff) | (std::uint32_t(a) & 255) << 24;
            }
        }
        return out;
    });
}

void Schematica::place(Vec3 cam) const {
    sdk::draw::translate(float((rot == 270 || rot == 180) + Schematica::x - (Schematica::x < 0)) - cam.x, float(Schematica::y) - cam.y, float((rot == 90 || rot == 180) + Schematica::z - (Schematica::z < 0)) - cam.z);
    const float angle = float(rot) * 0.017453292f, c = std::cos(angle), s = std::sin(angle);
    float* m = sdk::draw::matrix().m;
    for (int i = 0; i < 4; ++i) {
        const float mx = m[i], my = m[4 + i], mz = m[8 + i];
        m[i] = c * mx - s * mz;
        m[4 + i] = ((1 - c) + c) * my;
        m[8 + i] = s * mx + c * mz;
    }
}

void Schematica::drawEntities(Vec3 cam) {
    const auto& game = sdk::backend();
    for (const auto& e : loaded.entities) if (e.entity) e.entity->position = toWorld(e.at);
    const float pitch = game.playerRotation.x * 0.017453292f, yaw = game.playerRotation.y * 0.017453292f;
    const Vec3 look{-std::sin(yaw) * std::cos(pitch), -std::sin(pitch), std::cos(yaw) * std::cos(pitch)};
    const auto in = [](int v, int from, int size) { return v >= from && v < from + size; };
    for (const auto& e : loaded.entities) {
        if (!e.entity || !in(e.at.x, offsetX, maxWidth) || !in(e.at.y, offsetY, maxHeight) || !in(e.at.z, offsetZ, maxLength)) continue;
        const BlockPos at = toWorld(e.at);
        const Vec3 d{float(at.x) + 0.5f - cam.x, float(at.y) + 0.5f - cam.y, float(at.z) + 0.5f - cam.z};
        const float distance = std::sqrt(d.x * d.x + d.y * d.y + d.z * d.z);
        if (distance > 64 || (!game.cameraMode && distance > 2 && look.x * d.x + look.y * d.y + look.z * d.z < distance * -0.17f)) continue;   // too far or behind the camera
        const sdk::BlockView* actual = loadedBlock(at);
        if (actual && actual->id) continue;
        sdk::BlockEntity& entity = *e.entity;
        entity.position = at;
        entity.min = {float(at.x), float(at.y), float(at.z)};
        entity.max = {float(at.x + 1), float(at.y + 1), float(at.z + 1)};
        const sdk::BlockView* block = loaded.get(loaded.blocks, e.at);
        if (block && block->shortName.find("chest") != std::string::npos && entity.pair) {
            entity.pairPosition = entity.pair->position;
            entity.pairFlags = std::uint8_t((entity.pairFlags & ~2) | (entity.pairPosition.x == at.x ? 2 : 0));
        }
        sdk::draw::blockEntity(entity, block);
    }
}
