#include "FogColor.h"
#include <algorithm>
#include <cmath>
#include <format>
#include "../core/Memory.h"
#include "../sdk/Game.h"

FogColor::FogColor() : Module(0, Category::Category0, XS("Changes the fog color")) {
    addBool(XS("Rainbow"), XS("Rainbow fog"), &rainbow, true);
    addColor(XS("Color"), XS("Custom fog color"), &color, Color{1.0f, 0.0f, 1.0f, 1.0f}, [this] { return !rainbow; });
}

// 0x2e0370
std::string FogColor::getName() {
    return XS("FogColor");
}

// 0x2e04c0
std::string FogColor::getTranslationKey() {
    return XS("mod.fog_color.name");
}
