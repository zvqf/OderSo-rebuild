#include "AntiSpam.h"
#include <algorithm>
#include <cmath>
#include <format>
#include "../core/Memory.h"
#include "../sdk/Game.h"

AntiSpam::AntiSpam() : Module(0, Category::Category4, XS("Prevents chat from getting spammed")) {
}

// 0x4ae530
std::string AntiSpam::getName() {
    return XS("AntiSpam");
}

// 0x4ae680
std::string AntiSpam::getTranslationKey() {
    return XS("mod.anti_spam.name");
}

// 0x4ae810
void AntiSpam::onEnable() {
    for (const auto& line : sdk::backend().chatMessages) ++counts[line];   // the messages already shown
}

// 0x4aebb0
void AntiSpam::onDisable() {
    counts.clear();
}
