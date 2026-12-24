#include "SnapLook.h"
#include <algorithm>
#include <cmath>
#include <format>
#include "../core/Memory.h"
#include "../sdk/Game.h"

SnapLook::SnapLook() : Module(0, Category::Category0, XS("Sets perspective to third person while the module is active")) {
    mode.add(XS("Front"), 0).add(XS("Back"), 1);
    addEnum(XS("Mode"), XS(""), &mode, 0);
}

// 0x207f70
std::string SnapLook::getName() {
    return XS("SnapLook");
}

// 0x2080c0
std::string SnapLook::getTranslationKey() {
    return XS("mod.snap_look.name");
}

// 0x67ae0
bool SnapLook::isHold() {
    return true;
}
