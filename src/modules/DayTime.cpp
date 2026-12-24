#include "DayTime.h"
#include <algorithm>
#include <cmath>
#include <format>
#include "../core/Memory.h"
#include "../sdk/Game.h"

DayTime::DayTime() : TextHudModule(0, Category::Category0, XS("Displays level time")) {
    removeSuffix();
    daytimeFormat.add(XS("Ticks"), 0).add(XS("24 hours"), 1).add(XS("12 hours"), 2);
    addEnum(XS("DayTime format"), XS("Day time format"), &daytimeFormat, 0);
}

// 0x3eec40
std::string DayTime::getName() {
    return XS("DayTime");
}

// 0x3eed90
std::string DayTime::getTranslationKey() {
    return XS("mod.day_time.name");
}

// 0x3eef20
void DayTime::initPosition() {
    if (x != -1.0f || y != -1.0f) return;
    x = 2.0f;
    y = 95.0f;
}

// 0x3eef60
std::string DayTime::getText() {
    if (!sdk::getLocalPlayer()) return {};
    int t = sdk::getLevelTime();
    if (daytimeFormat.selected > 0) t += 6000;                // the day starts at 6 am
    t %= 24000;
    std::string s;
    if (daytimeFormat.selected == 0) s = std::to_string(t);
    else {
        int hour = t / 1000;
        const int minute = static_cast<int>(static_cast<float>(t % 1000 / 10) * 60.0f / 100.0f);
        if (daytimeFormat.selected == 2) { hour %= 12; if (hour == 0) hour = 12; }
        s = std::format("{}:{:02d}", hour, minute);
        if (daytimeFormat.selected == 2) s += t < 12000 ? " AM" : " PM";
    }
    if (modTextType.selected == Prefix) s = "Time: " + s;
    return bracketed(std::move(s));
}
