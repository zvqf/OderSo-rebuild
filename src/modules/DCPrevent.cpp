#include "DCPrevent.h"
#include <algorithm>
#include <cmath>
#include <format>
#include "../core/Memory.h"
#include "../sdk/Game.h"

DCPrevent::DCPrevent() : Module(0, Category::Category3, XS("Prevents double clicks, delay may need adjustment")) {
    addInt(XS("Delay"), XS("Delay in milliseconds between clicks"), &delay, 10, 5, 20);
}

// 0x3ecf60
std::string DCPrevent::getName() {
    return XS("DCPrevent");
}

// 0x3ed0c0
std::string DCPrevent::getTranslationKey() {
    return XS("mod.dc_prevent.name");
}

// 0x3ed250
void DCPrevent::onEnable() {
    lastLeft = lastRight = 0;
}
