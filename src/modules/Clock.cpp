#include "Clock.h"
#include <algorithm>
#include <cmath>
#include <format>
#include "../core/Memory.h"
#include "../sdk/Game.h"

Clock::Clock() : TextHudModule(0, Category::Category0, XS("Displays the system's time")) {
    removeSuffix();
    timeFormat.add(XS("24 hours"), 0).add(XS("12 hours"), 1);
    addEnum(XS("Time format"), XS(""), &timeFormat, 0);
    timeSeparator.add(XS(":"), 0).add(XS("."), 1);
    addEnum(XS("Time separator"), XS(""), &timeSeparator, 0);
    addBool(XS("Seconds"), XS(""), &seconds, false);
    addBool(XS("Date"), XS(""), &date, true);
    addBool(XS("Full year"), XS(""), &fullYear, true, [this] { return date; });
    dateFormat.add(XS("DDMMYY"), 0).add(XS("MMDDYY"), 1).add(XS("YYMMDD"), 2);
    addEnum(XS("Date format"), XS(""), &dateFormat, 0);
    dateSeparator.add(XS("."), 0).add(XS("-"), 1).add(XS("/"), 2);
    addEnum(XS("Date separator"), XS(""), &dateSeparator, 0);
}

// 0x3c1740
std::string Clock::getName() {
    return XS("Clock");
}

// 0x3c1890
std::string Clock::getTranslationKey() {
    return XS("mod.clock.name");
}

// 0x3c1a00
void Clock::initPosition() {
    if (x != -1.0f || y != -1.0f) return;
    x = 2.0f;
    y = 155.0f;
}

// 0x3c1a40
std::string Clock::getText() {
    const sdk::LocalTime t = sdk::getLocalTime();
    const bool half = timeFormat.selected == 1;
    int hour = t.hour;
    if (half) { hour %= 12; if (hour == 0) hour = 12; }
    const std::string ts = timeSeparator.current().name, ds = dateSeparator.current().name;
    std::string s = modTextType.selected == Prefix ? "Clock: " : "";
    s += std::format("{:02d}{}{:02d}", hour, ts, t.minute);
    if (seconds) s += std::format("{}{:02d}", ts, t.second);
    if (half) s += t.hour < 12 ? " AM" : " PM";
    if (date) {
        const std::string y = fullYear ? std::format("{:04d}", t.year) : std::format("{:02d}", t.year % 100);
        switch (dateFormat.selected) {
            case 1: s += std::format(" {:02d}{}{:02d}{}{}", t.month, ds, t.day, ds, y); break;
            case 2: s += std::format(" {}{}{:02d}{}{:02d}", y, ds, t.month, ds, t.day); break;
            default: s += std::format(" {:02d}{}{:02d}{}{}", t.day, ds, t.month, ds, y); break;
        }
    }
    return bracketed(std::move(s));
}
