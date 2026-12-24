#include "GlintColor.h"
#include <algorithm>
#include <cmath>
#include <format>
#include "../core/Memory.h"
#include "../sdk/Game.h"

GlintColor::GlintColor() : Module(0, Category::Category0, XS("Allows you to change the color of enchant glint on items and armor.")) {
    addBool(XS("Rainbow"), XS("Will change the color to a constantly changing rainbow"), &rainbow, true);
    addColor(XS("Color"), XS("The glint color"), &color, Color{0.3799999952316284f, 0.1899999976158142f, 0.6079999804496765f, -1.0f}, [this] { return !rainbow; });
    addFloat(XS("Opacity"), XS("How strong the glint is"), &opacity, 1.0f, 0.0f, 1.0f);
}

// 0x2e3cd0
std::string GlintColor::getName() {
    return XS("GlintColor");
}

// 0x2e3e40
std::string GlintColor::getTranslationKey() {
    return XS("mod.glint_color.name");
}

// 0x2e3fd0
void GlintColor::onFrame() {
    applied = rainbow ? ::rainbow() : color;
    const float k = std::sqrt(opacity);
    applied.r *= k;
    applied.g *= k;
    applied.b *= k;
}
