#include "TimeChanger.h"
#include <algorithm>
#include <cmath>
#include <format>
#include "../core/Memory.h"
#include "../sdk/Game.h"

TimeChanger::TimeChanger() : Module(0, Category::Category0, XS("Changes the local time")) {
    addBool(XS("Real life time"), XS("Uses the system's time as the ingame time"), &realLifeTime, false);
    addBool(XS("Custom time passage speed"), XS("Use a custom tick amount for the passing time"), &customTimePassageSpeed, false, [this] { return !realLifeTime; });
    addInt(XS("Time passage speed"), XS("Speed in ticks time should advance per tick"), &timePassageSpeed, 3, 0, 100, [this] { return !realLifeTime && customTimePassageSpeed; });
    addInt(XS("Time"), XS("Target time"), &time, 6000, 0, 24000, [this] { return !realLifeTime && !customTimePassageSpeed; });
}

// 0x21df20
std::string TimeChanger::getName() {
    return XS("TimeChanger");
}

// 0x21e080
std::string TimeChanger::getTranslationKey() {
    return XS("mod.time_changer.name");
}

// 0x21e220
void TimeChanger::onTick() {
    if (customTimePassageSpeed && currentTime != -1) { currentTime += timePassageSpeed; return; }
    currentTime = sdk::getLevelTime();
}

// 0x21e210
void TimeChanger::onEnable() {
    currentTime = -1;
}
