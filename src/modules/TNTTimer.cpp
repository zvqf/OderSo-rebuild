#include "TNTTimer.h"
#include <algorithm>
#include <cmath>
#include <format>
#include "../core/Memory.h"
#include "../sdk/Game.h"

TNTTimer::TNTTimer() : Module(0, Category::Category0, XS("Displays the time until a TNT block explodes")) {
    addBool(XS("Time only"), XS("Only display the TNT time"), &timeOnly, false);
}

// 0x218c30
std::string TNTTimer::getName() {
    return XS("TNTTimer");
}

// 0x218d80
std::string TNTTimer::getTranslationKey() {
    return XS("mod.tnt_timer.name");
}
