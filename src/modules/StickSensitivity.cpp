#include "StickSensitivity.h"
#include <algorithm>
#include <cmath>
#include <format>
#include "../core/Memory.h"
#include "../sdk/Game.h"

StickSensitivity::StickSensitivity() : Module(0, Category::Category4, XS("More precise stick sensitivity options")) {
    addFloat(XS("Dead zone LS X"), XS("Dead zone for the X-axis on the left stick"), &deadZoneLSX, 0.0f, 0.0f, 1.0f);
    addFloat(XS("Dead zone LS Y"), XS("Dead zone for the Y-axis on the left stick"), &deadZoneLSY, 0.0f, 0.0f, 1.0f);
    addFloat(XS("Dead zone RS X"), XS("Dead zone for the X-axis on the right stick"), &deadZoneRSX, 0.0f, 0.0f, 1.0f);
    addFloat(XS("Dead zone RS Y"), XS("Dead zone for the Y-axis on the right stick"), &deadZoneRSY, 0.0f, 0.0f, 1.0f);
    addFloat(XS("Multiplier LS X"), XS("Multiplier for the X-axis on the left stick"), &multiplierLSX, 1.0f, 0.5f, 3.0f);
    addFloat(XS("Multiplier LS Y"), XS("Multiplier for the Y-axis on the left stick"), &multiplierLSY, 1.0f, 0.5f, 3.0f);
    addFloat(XS("Multiplier RS X"), XS("Multiplier for the X-axis on the right stick"), &multiplierRSX, 1.0f, 0.5f, 3.0f);
    addFloat(XS("Multiplier RS Y"), XS("Multiplier for the Y-axis on the right stick"), &multiplierRSY, 1.0f, 0.5f, 3.0f);
}

// 0x20b740
std::string StickSensitivity::getName() {
    return XS("StickSensitivity");
}

// 0x20b8e0
std::string StickSensitivity::getTranslationKey() {
    return XS("mod.stick_sensitivity.name");
}
