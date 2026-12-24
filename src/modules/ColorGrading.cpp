#include "ColorGrading.h"
#include <algorithm>
#include <cmath>
#include <format>
#include "../core/Memory.h"
#include "../sdk/Game.h"

ColorGrading::ColorGrading() : Module(0, Category::Category0, XS("Changes the overall color appearance of the game")) {
    addFloat(XS("Saturation"), XS("Color strength, 0 is grayscale"), &saturation, 1.0f, 0.0f, 5.0f);
    addFloat(XS("Contrast"), XS("Difference between dark and bright colors"), &contrast, 1.0f, 0.0f, 2.0f);
    addFloat(XS("Brightness"), XS("Adjusts the overall brightness"), &brightness, 1.0f, 0.0f, 2.0f);
    addFloat(XS("Hue"), XS("Rotates all colors around the color wheel"), &hue, 0.0f, -180.0f, 180.0f);
}

// 0x3c9f20
std::string ColorGrading::getName() {
    return XS("ColorGrading");
}

// 0x3ca080
std::string ColorGrading::getTranslationKey() {
    return XS("mod.colorgrading.name");
}
