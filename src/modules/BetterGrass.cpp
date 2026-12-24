#include "BetterGrass.h"
#include <algorithm>
#include <cmath>
#include <format>
#include "../core/Memory.h"
#include "../sdk/Game.h"

BetterGrass::BetterGrass() : Module(0, Category::Category0, XS("Makes grass and related blocks use the top texture on the sides")) {
    mode.add(XS("Fancy"), 0).add(XS("Fast"), 1);
    addEnum(XS("Mode"), XS("Render mode (fancy = checks diagonal blocks; fast = always changes side textures to top texture)"), &mode, 0);
}

// 0x4c3480
std::string BetterGrass::getName() {
    return XS("BetterGrass");
}

// 0x4c35e0
std::string BetterGrass::getTranslationKey() {
    return XS("mod.better_grass.name");
}

// 0x4c3770
void BetterGrass::onEnable() {
    lastMode = mode.selected;
    sdk::rebuildAllChunks();
}

// 0x4c3910
void BetterGrass::onDisable() {
    sdk::rebuildAllChunks();
}

// 0x4c3a90
void BetterGrass::onRenderLevel(void* ctx) {
    if (lastMode == mode.selected) return;
    lastMode = mode.selected;
    sdk::rebuildAllChunks();
}
