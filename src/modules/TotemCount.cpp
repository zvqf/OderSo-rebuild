#include "TotemCount.h"
#include <algorithm>
#include <cmath>
#include <format>
#include "../core/Memory.h"
#include "../sdk/Game.h"

TotemCount::TotemCount() : TextHudModule(0, Category::Category0, XS("Displays the amount of totems in your inventory")) {
}

// 0x2223c0
std::string TotemCount::getName() {
    return XS("TotemCount");
}

// 0x222530
std::string TotemCount::getTranslationKey() {
    return XS("mod.totem_count.name");
}

// 0x2226c0
void TotemCount::onTick() {
    if (!sdk::getLocalPlayer()) return;
    if (tick++ < 1) return;                                 // every other tick
    count = 0;
    tick = 0;
    const auto& inventory = sdk::backend().inventory;       // 36 slots
    for (const auto& stack : inventory)
        if (stack && stack->name == XS("totem_of_undying")) count += 1;
    const auto& off = sdk::backend().offhand;
    if (off && off->name == XS("totem_of_undying")) ++count;
}

// 0x222d30
void TotemCount::initPosition() {
    if (x != -1.0f || y != -1.0f) return;
    x = 2.0f;
    y = 165.0f;
}

// 0x222d70
std::string TotemCount::getText() {
    std::string s;
    switch (modTextType.selected) {
        case Prefix: s = std::format("Totems: {}", count); break;
        case Suffix: s = std::format("{} totems", count); break;
        default: s = std::format("{}", count); break;
    }
    return bracketed(std::move(s));
}
