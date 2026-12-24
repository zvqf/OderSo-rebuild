#include "NoAnimTextures.h"
#include <algorithm>
#include <cmath>
#include <format>
#include "../core/Memory.h"
#include "../sdk/Game.h"

NoAnimTextures::NoAnimTextures() : Module(0, Category::Category3, XS("Disables animated textures (e.g. fire)")) {
    addBool(XS("Throttle updates"), XS("Throttles the updates per second of the texture"), &throttleUpdates, false);
    addInt(XS("Updates per second"), XS(""), &updatesPerSecond, 20, 1, 20, [this] { return throttleUpdates; });
}

// 0x27f880
std::string NoAnimTextures::getName() {
    return XS("NoAnimTextures");
}

// 0x27f9f0
std::string NoAnimTextures::getTranslationKey() {
    return XS("mod.no_anim_textures.name");
}
