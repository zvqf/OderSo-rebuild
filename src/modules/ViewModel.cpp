#include "ViewModel.h"
#include <algorithm>
#include <cmath>
#include <format>
#include "../core/Memory.h"
#include "../sdk/Game.h"

ViewModel::ViewModel() : Module(0, Category::Category0, XS("Custom item view model.")) {
    addBool(XS("Swap hands"), XS("Swaps the main hand and the offhand"), &swapHands, false);
    addButton(XS("Reset"), XS("Reset transformation"), [this] { reset(); }, XS("Reset"));
    addBool(XS("Translate"), XS("Reposition"), &translate, true);
    addBool(XS("Scale"), XS("Rescaling"), &scale, true);
    addBool(XS("Rotate"), XS("Rotation"), &rotate, false);
    addFloat(XS("TranslateX"), XS(""), &translatex, 0.0f, -2.0f, 2.0f, [this] { return translate; });
    addFloat(XS("TranslateY"), XS(""), &translatey, 0.0f, -2.0f, 2.0f, [this] { return translate; });
    addFloat(XS("TranslateZ"), XS(""), &translatez, 0.0f, -2.0f, 2.0f, [this] { return translate; });
    addFloat(XS("ScaleX"), XS(""), &scalex, 1.0f, 0.0f, 2.0f, [this] { return scale; });
    addFloat(XS("ScaleY"), XS(""), &scaley, 1.0f, 0.0f, 2.0f, [this] { return scale; });
    addFloat(XS("ScaleZ"), XS(""), &scalez, 1.0f, 0.0f, 2.0f, [this] { return scale; });
    addFloat(XS("AxisX"), XS(""), &axisx, 0.0f, -180.0f, 180.0f, [this] { return rotate; });
    addFloat(XS("AxisY"), XS(""), &axisy, 0.0f, -180.0f, 180.0f, [this] { return rotate; });
    addFloat(XS("AxisZ"), XS(""), &axisz, 0.0f, -180.0f, 180.0f, [this] { return rotate; });
}

// 0x228c70
std::string ViewModel::getName() {
    return XS("ViewModel");
}

// 0x228dd0
std::string ViewModel::getTranslationKey() {
    return XS("mod.view_model.name");
}

// 0x228f60
std::vector<std::string> ViewModel::getAliases() {
    return {XS("swaphands"), XS("swaphands")};
}

void ViewModel::reset() {
    scalex = scaley = scalez = 1.0f;
    translatex = translatey = translatez = 0.0f;
    axisx = axisy = axisz = 0.0f;
}
