#include "NoFilter.h"
#include <algorithm>
#include <cmath>
#include <format>
#include "../core/Memory.h"
#include "../sdk/Game.h"

NoFilter::NoFilter() : Module(0, Category::Category3, XS("Disables the built in swearing censorship.")) {
}

// 0x27fdf0
std::string NoFilter::getName() {
    return XS("NoFilter");
}

// 0x27ff40
std::string NoFilter::getTranslationKey() {
    return XS("mod.no_filter.name");
}

// 0x2800d0
void NoFilter::onEnable() {
    sdk::backend().profanityFilter = false;
}

// 0x2800f0
void NoFilter::onDisable() {
    sdk::backend().profanityFilter = true;
}
