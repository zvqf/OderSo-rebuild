#include "CPSLimiter.h"
#include <algorithm>
#include <cmath>
#include <format>
#include "../core/Memory.h"
#include "../sdk/Game.h"

CPSLimiter::CPSLimiter() : Module(0, Category::Category3, XS("Limits CPS")) {
    addBool(XS("Limit left"), XS(""), &limitLeft, true);
    addInt(XS("Delay left"), XS("Delay in milliseconds for the left mouse button"), &delayLeft, 18, 1, 1000, [this] { return limitLeft; });
    addBool(XS("Limit right"), XS(""), &limitRight, true);
    addInt(XS("Delay right"), XS("Delay in milliseconds for the right mouse button"), &delayRight, 18, 1, 1000, [this] { return limitRight; });
}

// 0x39c890
std::string CPSLimiter::getName() {
    return XS("CPSLimiter");
}

// 0x39ca00
std::string CPSLimiter::getTranslationKey() {
    return XS("mod.cps_limiter.name");
}

// 0x39cb90
void CPSLimiter::onEnable() {
    lastLeft = lastRight = 0;
}
