#include "FPS.h"
#include <algorithm>
#include <cmath>
#include <format>
#include "../core/Memory.h"
#include "../sdk/Game.h"

FPS::FPS() : TextHudModule(0, Category::Category0, XS("Displays FPS")) {
}

// 0x2ddfa0
std::string FPS::getName() {
    return XS("FPS");
}

// 0x2de0e0
std::string FPS::getTranslationKey() {
    return XS("mod.fps.name");
}

// 0x2de240
void FPS::initPosition() {
    if (x != -1.0f || y != -1.0f) return;
    x = 2.0f;
    y = 65.0f;
}

// 0x2de280
std::string FPS::getText() {
    std::string s;
    switch (modTextType.selected) {
        case Prefix: s = std::format("FPS: {}", sdk::backend().fps); break;
        case Suffix: s = std::format("{} FPS", sdk::backend().fps); break;
        default: s = std::format("{}", sdk::backend().fps); break;
    }
    return bracketed(std::move(s));
}
