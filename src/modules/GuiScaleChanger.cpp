#include "GuiScaleChanger.h"
#include <algorithm>
#include <cmath>
#include <format>
#include "../core/Memory.h"
#include "../sdk/Game.h"

GuiScaleChanger::GuiScaleChanger() : Module(0, Category::Category0, XS("Changes the gui scale")) {
    addFloat(XS("Scale"), XS(""), &scale, 3.0f, 1.0f, 10.0f);
    addBool(XS("Round"), XS("Rounds the scale to the nearest full number"), &round, false);
}

// 0x2e4f60
std::string GuiScaleChanger::getName() {
    return XS("GuiScaleChanger");
}

// 0x2e5100
std::string GuiScaleChanger::getTranslationKey() {
    return XS("mod.gui_scale_changer.name");
}

// 0x2e5290
void GuiScaleChanger::onEnable() {
    lastScale = -1.0f;
    _unk84 = false;
}

// 0x2e52b0
void GuiScaleChanger::onDisable() {
    sdk::refreshGuiScale();
}

// 0x2e5370
void GuiScaleChanger::onFrame() {
    if (lastScale == scale && _unk84 == round) return;
    lastScale = scale;
    _unk84 = round;
    sdk::refreshGuiScale();
}
