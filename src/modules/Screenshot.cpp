#include "Screenshot.h"
#include <algorithm>
#include <cmath>
#include <format>
#include "../core/Memory.h"
#include "../sdk/Game.h"

Screenshot::Screenshot() : Module(0, Category::Category4, XS("Takes a screenshot")) {
    addBool(XS("Hide UI"), XS("Hides the UI"), &hideUI, false);
    addBool(XS("Print saved"), XS("Prints where the screenshot got saved"), &printSaved, true);
    addBool(XS("Print folder"), XS("Prints the client's folder when the first screenshot is created"), &printFolder, true);
    addBool(XS("Copy to clipboard"), XS("Copies the screenshot to your clipboard"), &copyToClipboard, true);
}

// 0x1e4070
std::string Screenshot::getName() {
    return XS("Screenshot");
}

// 0x1e41e0
std::string Screenshot::getTranslationKey() {
    return XS("mod.screenshot.name");
}
