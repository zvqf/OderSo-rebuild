#include "CPS.h"
#include <algorithm>
#include <cmath>
#include <format>
#include "../core/Memory.h"
#include "../sdk/Game.h"

CPS::CPS() : TextHudModule(0, Category::Category0, XS("Displays CPS")) {
    addBool(XS("Right CPS"), XS("Shows CPS of the right button"), &rightCPS, true);
    separator.add(XS("-"), 0).add(XS("|"), 1);
    addEnum(XS("Separator"), XS(""), &separator, 0, [this] { return rightCPS; });
}

// 0x39a190
std::string CPS::getName() {
    return XS("CPS");
}

// 0x39a2d0
std::string CPS::getTranslationKey() {
    return XS("mod.cps.name");
}

// 0x39a430
void CPS::initPosition() {
    if (x != -1.0f || y != -1.0f) return;
    x = 2.0f;
    y = 75.0f;
}

// 0x39a470
std::string CPS::getText() {
    const int left = sdk::backend().leftCps, right = sdk::backend().rightCps;
    std::string s = rightCPS ? std::format("{} {} {}", left, separator.current().name, right) : std::format("{}", left);
    if (modTextType.selected == Prefix) s = "CPS: " + s;
    if (modTextType.selected == Suffix) s += " CPS";
    return bracketed(std::move(s));
}
