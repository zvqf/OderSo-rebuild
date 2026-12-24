#include "NightMode.h"
#include <algorithm>
#include <cmath>
#include <format>
#include "../core/Memory.h"
#include "../sdk/Game.h"

NightMode::NightMode() : Module(0, Category::Category0, XS("Darkens the environment.")) {
}

// 0x27e1f0
std::string NightMode::getName() {
    return XS("NightMode");
}

// 0x27e350
std::string NightMode::getTranslationKey() {
    return XS("mod.night_mode.name");
}

// 0x27e4e0
void NightMode::onEnable() {
    // fog color and night mode exclude each other (0x27ea70)
    if (Module* other = ModuleManager::instance->find(XS("FogColor")); other && other->enabled) other->disable();
}
