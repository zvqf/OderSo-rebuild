#include "Fullbright.h"
#include <algorithm>
#include <cmath>
#include <format>
#include "../core/Memory.h"
#include "../sdk/Game.h"

Fullbright::Fullbright() : Module(0, Category::Category0, XS("Puts your gamma to max.")) {
    addFloat(XS("Gamma"), XS("Brightness"), &gamma, 25.0f, -25.0f, 25.0f);
}

// 0x2e25d0
std::string Fullbright::getName() {
    return XS("Fullbright");
}

// 0x2e2740
std::string Fullbright::getTranslationKey() {
    return XS("mod.fullbright.name");
}
