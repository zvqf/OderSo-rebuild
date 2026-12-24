#include "DebugUtils.h"
#include <algorithm>
#include <cmath>
#include <format>
#include "../core/Memory.h"
#include "../sdk/Game.h"
#include <cstdint>

DebugUtils::DebugUtils() : Module(0, Category::Category0, XS("Miscellaneous debug utilities")) {
    auto* blockStandingOn = new BlockStandingOn;
    renderers.push_back(blockStandingOn);
    auto* collisions = new Collisions;
    renderers.push_back(collisions);
    auto* heightMap = new HeightMap;
    renderers.push_back(heightMap);
    auto* mobPath = new MobPath;
    renderers.push_back(mobPath);
    auto* neighborsUpdate = new NeighborsUpdate;
    renderers.push_back(neighborsUpdate);
    auto* note = new Note;
    renderers.push_back(note);
    auto* powerLevel = new PowerLevel;
    renderers.push_back(powerLevel);
    auto* structures = new Structures;
    renderers.push_back(structures);
    auto* waterLevel = new WaterLevel;
    renderers.push_back(waterLevel);
    addInt(XS("Block radius"), XS("Radius of scanned blocks used by some debug utils"), &blockRadius, 10, 1, 20);
    addInt(XS("Refresh rate"), XS("Interval of util refreshing"), &refreshRate, 10, 1, 40);
    addBool(XS("BlockStandingOn"), XS("Shows the block entities are standing on"), &blockStandingOn->enabled, true);
    addFloat(XS("[BlockStandingOn] Radius"), XS("The radius to check entities"), &blockStandingOn->radius, 16.0f, 2.0f, 30.0f, [blockStandingOn] { return blockStandingOn->enabled; });
    addColor(XS("[BlockStandingOn] Player color"), XS("Color of the block you're standing on"), &blockStandingOn->playerColor, Color{1.0f, 0.0f, 0.0f, 1.0f}, [blockStandingOn] { return blockStandingOn->enabled; });
    addColor(XS("[BlockStandingOn] Entity color"), XS("Color of the block other entities are standing on"), &blockStandingOn->entityColor, Color{0.0f, 1.0f, 0.0f, 1.0f}, [blockStandingOn] { return blockStandingOn->enabled; });
    addBool(XS("Collisions"), XS("Shows block collisions"), &collisions->enabled, true);
    addColor(XS("[Collisions] Outline color"), XS("Color of the collision boxes"), &collisions->outlineColor, Color{1.0f, 1.0f, 1.0f, 1.0f}, [collisions] { return collisions->enabled; });
    addInt(XS("[Collisions] Radius"), XS("Radius to check for collisions"), &collisions->radius, 6, 1, 10, [collisions] { return collisions->enabled; });
    addBool(XS("HeightMap"), XS("Shows the highest blocks and highest blocks it can rain on"), &heightMap->enabled, true);
    addColor(XS("[HeightMap] Block color"), XS("Color of the highest blocks"), &heightMap->blockColor, Color{0.0f, 0.699999988079071f, 0.0f, 1.0f}, [heightMap] { return heightMap->enabled; });
    addColor(XS("[HeightMap] Rain color"), XS("Color of the highest block it can rain on"), &heightMap->rainColor, Color{0.0f, 0.0f, 0.5f, 1.0f}, [heightMap] { return heightMap->enabled; });
    addBool(XS("MobPath"), XS("Renders the path mobs take (local worlds only)"), &mobPath->enabled, false);
    addColor(XS("[MobPath] Box color"), XS("Color of path boxes"), &mobPath->boxColor, Color{0.0f, 0.0f, 1.0f, 0.5f}, [mobPath] { return mobPath->enabled; });
    addColor(XS("[MobPath] Current color"), XS("Color of the current box"), &mobPath->currentColor, Color{1.0f, 0.0f, 0.0f, 0.5f}, [mobPath] { return mobPath->enabled; });
    addBool(XS("[MobPath] Show goal"), XS("Displays the goal"), &mobPath->showGoal, true, [mobPath] { return mobPath->enabled; });
    addColor(XS("[MobPath] Goal color"), XS("Color of the goal box"), &mobPath->goalColor, Color{0.0f, 1.0f, 0.0f, 0.5f}, [mobPath] { return mobPath->enabled && mobPath->showGoal; });
    addBool(XS("[MobPath] Show box type"), XS("Displays the box type"), &mobPath->showBoxType, true, [mobPath] { return mobPath->enabled; });
    addColor(XS("[MobPath] Text color"), XS("Color of the box type text"), &mobPath->textColor, Color{1.0f, 1.0f, 1.0f, 1.0f}, [mobPath] { return mobPath->enabled && mobPath->showBoxType; });
    addBool(XS("[MobPath] Show path"), XS("Shows the path as a line"), &mobPath->showPath, true, [mobPath] { return mobPath->enabled; });
    addBool(XS("NeighborsUpdate"), XS("Shows block updates (local worlds only)"), &neighborsUpdate->enabled, false);
    addColor(XS("[NeighborsUpdate] Box color"), XS("Color of the boxes"), &neighborsUpdate->boxColor, Color{1.0f, 1.0f, 1.0f, 1.0f}, [neighborsUpdate] { return neighborsUpdate->enabled; });
    addBool(XS("[NeighborsUpdate] Show update count"), XS("Show how often a block has been updated in a tick"), &neighborsUpdate->showUpdateCount, true, [neighborsUpdate] { return neighborsUpdate->enabled; });
    addColor(XS("[NeighborsUpdate] Text color"), XS("Color of the update count text"), &neighborsUpdate->textColor, Color{1.0f, 1.0f, 1.0f, 1.0f}, [neighborsUpdate] { return neighborsUpdate->enabled && neighborsUpdate->showUpdateCount; });
    addBool(XS("Note"), XS("Shows notes and instruments of note blocks"), &note->enabled, true);
    addBool(XS("[Note] Show server warning"), XS("Shows a warning when used on a server"), &note->showServerWarning, true, [note] { return note->enabled; });
    addBool(XS("[Note] Use note color"), XS("Uses the note's color for the text"), &note->useNoteColor, true, [note] { return note->enabled; });
    addColor(XS("[Note] Text color"), XS(""), &note->textColor, Color{1.0f, 1.0f, 1.0f, 1.0f}, [note] { return note->enabled && !note->useNoteColor; });
    note->displayedText.add(XS("Note"), 0).add(XS("Instrument"), 1).add(XS("Both"), 2);
    addEnum(XS("[Note] Displayed text"), XS("If the note, the instrument or both should be shown"), &note->displayedText, 2, [note] { return note->enabled; });
    note->displayedNote.add(XS("Note level"), 0).add(XS("Note"), 1).add(XS("Both"), 2);
    addEnum(XS("[Note] Displayed note"), XS("If the note level, the note itself or both should be shown"), &note->displayedNote, 2, [note] { return note->enabled && note->displayedText.selected != 1; });
    note->displayedAccidental.add(XS("Sharp"), 0).add(XS("Flat"), 1);
    addEnum(XS("[Note] Displayed accidental"), XS("Which accidental type should be shown for notes"), &note->displayedAccidental, 0, [note] { return note->enabled && note->displayedText.selected != 1 && note->displayedNote.selected != 0; });
    addBool(XS("PowerLevel"), XS("Shows the power level of redstone wires and repeater delay"), &powerLevel->enabled, true);
    addBool(XS("[PowerLevel] Show power level"), XS("Shows the power level of redstone dust"), &powerLevel->showPowerLevel, true, [powerLevel] { return powerLevel->enabled; });
    addBool(XS("[PowerLevel] Show repeater delay"), XS("Shows the delay of repeaters"), &powerLevel->showRepeaterDelay, true, [powerLevel] { return powerLevel->enabled; });
    addColor(XS("[PowerLevel] Text color"), XS(""), &powerLevel->textColor, Color{1.0f, 0.0f, 0.0f, 1.0f}, [powerLevel] { return powerLevel->enabled; });
    addBool(XS("Structures"), XS("Renders boxes of structures (local worlds only)"), &structures->enabled, false);
    addColor(XS("[Structures] Box color"), XS("Color of the structure's box"), &structures->boxColor, Color{1.0f, 1.0f, 1.0f, 1.0f}, [structures] { return structures->enabled; });
    addColor(XS("[Structures] Start color"), XS("Color of the start structure piece"), &structures->startColor, Color{0.0f, 1.0f, 0.0f, 1.0f}, [structures] { return structures->enabled; });
    addColor(XS("[Structures] Piece color"), XS("Color of the structure pieces"), &structures->pieceColor, Color{0.0f, 0.0f, 1.0f, 1.0f}, [structures] { return structures->enabled; });
    addBool(XS("WaterLevel"), XS("Shows the water level of water blocks"), &waterLevel->enabled, true);
    addColor(XS("[WaterLevel] Box color"), XS("Color of boxes shown in water blocks"), &waterLevel->boxColor, Color{0.0f, 1.0f, 0.0f, 0.15000000596046448f}, [waterLevel] { return waterLevel->enabled; });
    addBool(XS("[WaterLevel] Show level text"), XS("Shows the water level text"), &waterLevel->showLevelText, true, [waterLevel] { return waterLevel->enabled; });
    addColor(XS("[WaterLevel] Level text color"), XS("Color of the water level text"), &waterLevel->levelTextColor, Color{0.0f, 0.0f, 0.0f, 1.0f}, [waterLevel] { return waterLevel->enabled && waterLevel->showLevelText; });
}

// 0x2b3c80
std::string DebugUtils::getName() {
    return XS("DebugUtils");
}

// 0x2b3df0
std::string DebugUtils::getTranslationKey() {
    return XS("mod.debug_utils.name");
}

// 0x2b3fc0
void DebugUtils::onTick() {
    if (!sdk::backend().hasLevel || !sdk::getLocalPlayer()) return;
    const Vec3 p = sdk::getPlayerPosition();
    const BlockPos at{int(std::floor(p.x)), int(std::floor(p.y)), int(std::floor(p.z))};
    if (at.x != lastBlock.x || at.y != lastBlock.y || at.z != lastBlock.z) { lastBlock = at; rebuild = true; }
    if (dirty) {
        if (!neighborsReady(at)) { rebuild = true; return; }
        dirty = false;
    }
    for (Renderer* r : renderers) if (r->active()) r->tick();
    if (++ticks >= refreshRate) {
        ticks = 0;
        rebuild = true;
        for (Renderer* r : renderers) if (r->active()) r->refresh();
    }
    if (lastRadius != blockRadius) { lastRadius = blockRadius; rebuild = true; }
    if (!rebuild) return;
    rebuild = false;
    Blocks around;
    const int side = blockRadius * 2;
    around.size = {side, side, side};
    around.floor = sdk::backend().minHeight;
    const BlockPos from{at.x - blockRadius, at.y - blockRadius, at.z - blockRadius};
    if (!sdk::backend().readBlocks || !sdk::backend().readBlocks(from, side, around.blocks)) return;
    for (Renderer* r : renderers) if (r->active()) r->build(around, from);
}

// 0x2b3f80
void DebugUtils::onEnable() {
    ticks = 0;
    dirty = rebuild = true;
    lastRadius = blockRadius;
    lastBlock = {0, -500, 0};
}

// 0x2b52e0
void DebugUtils::onFrame() {
    if (sdk::getLocalPlayer()) return;
    lastBlock = {0, -500, 0};
    dirty = rebuild = true;
}

// 0x2b4810
void DebugUtils::onRenderLevel(void* ctx) {
    if (!sdk::backend().hasLevel) return;
    for (Renderer* r : renderers) if (r->active()) r->frame();
    sdk::draw::tint({1, 1, 1, 1});
    const Vec3 camera = sdk::backend().cameraPosition;
    for (Renderer* r : renderers) {
        if (!r->active()) continue;
        sdk::draw::push();
        sdk::draw::translate(-(camera.x - r->origin.x), -(camera.y - r->origin.y), -(camera.z - r->origin.z));
        if (r->hasFaces() && r->faces) sdk::draw::replay(*r->faces);
        if (r->hasLines() && r->lines) sdk::draw::replay(*r->lines);
        sdk::draw::pop();
    }
    for (Renderer* r : renderers)
        if (r->active() && r->hasLabels())
            for (const Label& l : r->labels) drawLabel(l, {camera.x - r->origin.x, camera.y - r->origin.y, camera.z - r->origin.z});
}

// 0x2b5150
void DebugUtils::onReceivePacket(void* packet, bool* cancel) {
    const int id = sdk::getPacketId(packet);
    if (id == 0x3D) {                                       // ChangeDimension
        lastBlock = {0, -500, 0};
        dirty = rebuild = true;
        return;
    }
    if (id != 0x15 && id != 0x1A) return;                   // UpdateBlock, BlockEvent
    const Vec3 at = sdk::getPlayerPosition();
    const BlockPos from{int(std::floor(at.x)) - blockRadius, int(std::floor(at.y)) - blockRadius, int(std::floor(at.z)) - blockRadius};
    const BlockPos b = sdk::at<BlockPos>(packet, 0x30);
    const int n = blockRadius * 2;
    if (b.x < from.x || b.y < from.y || b.z < from.z || b.x >= from.x + n || b.y >= from.y + n || b.z >= from.z + n) return;
    lastBlock = from;
    rebuild = true;
}

// 0x18fcd0
void DebugUtils::vf36() {
    onFrame();
}

void DebugUtils::drawLabel(const Label& label, Vec3 camera) {
    sdk::draw::push();
    sdk::draw::translate(label.at.x - camera.x, label.at.y - camera.y, label.at.z - camera.z);
    if (label.facing) sdk::draw::rotate(sdk::backend().cameraRotation);
    float* m = sdk::draw::matrix().m;
    if (label.flat) for (int i = 0; i < 4; ++i) {              // lying down: a quarter turn around x
        constexpr float cosine = -4.371139e-08f;
        const float x = m[i], y = m[4 + i], z = m[8 + i];
        m[i] = (x * 0.99999994f + y * 0.0f) + z * 0.0f;
        m[4 + i] = (x * 0.0f + y * cosine) + z;
        m[8 + i] = (x * 0.0f - y) + z * cosine;
    }
    for (int i = 0; i < 4; ++i) {
        m[i] *= label.flat ? -label.scale : label.scale;
        m[4 + i] *= -label.scale;
        m[8 + i] *= label.scale;
    }
    const float x = label.centered ? float(-int(sdk::getTextWidth(label.text, 1.0f, 2))) * 0.5f : 0.0f;
    sdk::draw::label3D(x, 0, label.text, label.color);
    sdk::draw::pop();
}

bool DebugUtils::neighborsReady(BlockPos at) const {
    const int height = at.y - sdk::backend().minHeight;
    if (height < -16 || !sdk::backend().chunkInfo) return false;
    const std::size_t section = (height + 1) / 16;
    for (int x = -1; x <= 1; ++x)
        for (int z = -1; z <= 1; ++z) {
            const auto chunk = sdk::backend().chunkInfo((at.x >> 4) + x, (at.z >> 4) + z);
            if (!chunk || section >= chunk->states.size()) return false;
            if (const int state = chunk->states[section]; state != 0 && state != 7) return false;
        }
    return true;
}
