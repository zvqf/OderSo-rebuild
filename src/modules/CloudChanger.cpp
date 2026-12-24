#include "CloudChanger.h"
#include <algorithm>
#include <cmath>
#include <format>
#include "../core/Memory.h"
#include "../sdk/Game.h"

CloudChanger::CloudChanger() : Module(0, Category::Category0, XS("Changes the clouds")) {
    addBool(XS("Disable"), XS("Disables the clouds"), &disable_, false);
    addBool(XS("Change colors"), XS("Whether to change the clouds' colors"), &changeColors, true, [this] { return !disable_; });
    addBool(XS("Rainbow"), XS("Rainbow colored clouds"), &rainbow, false, [this] { return !disable_ && changeColors; });
    addColor(XS("Color"), XS("Cloud color"), &color, Color{1.0f, 1.0f, 1.0f, -1.0f}, [this] { return !rainbow && !disable_ && changeColors; });
    addFloat(XS("Opacity"), XS("Opacity of the clouds (\"Fancy\" graphics mode only)"), &opacity, 0.699999988079071f, 0.0f, 1.0f, [this] { return !disable_ && changeColors; });
    addBool(XS("Change height"), XS("Whether to change the clouds' height"), &changeHeight, true, [this] { return !disable_; });
    addFloat(XS("Height modifier"), XS(""), &heightModifier, 0.0f, -200.0f, 200.0f, [this] { return !disable_ && changeHeight; });
}

// 0x3c8040
std::string CloudChanger::getName() {
    return XS("CloudChanger");
}

// 0x3c81a0
std::string CloudChanger::getTranslationKey() {
    return XS("mod.cloud_changer.name");
}
