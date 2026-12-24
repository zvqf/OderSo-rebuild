#include "HurtColor.h"
#include <algorithm>
#include <cmath>
#include <format>
#include "../core/Memory.h"
#include "../sdk/Game.h"

HurtColor::HurtColor() : Module(0, Category::Category0, XS("Changes the hit color")) {
    addBool(XS("Rainbow"), XS(""), &rainbow, false);
    addColor(XS("Color"), XS(""), &color, Color{1.0f, 0.0f, 0.0f, -1.0f}, [this] { return !rainbow; });
    addFloat(XS("Opacity"), XS(""), &opacity, 0.6000000238418579f, 0.0f, 1.0f);
    addBool(XS("Armor"), XS("Also applies the hurt color to armor"), &armor, false);
}

// 0x369db0
std::string HurtColor::getName() {
    return XS("HurtColor");
}

// 0x369f10
std::string HurtColor::getTranslationKey() {
    return XS("mod.hurt_color.name");
}

// 0x36a0a0
void HurtColor::onEnable() {
    originalDisplacement = memory::readDisplacement(memory::address(0x36a190) + 3);
    value = new (memory::allocateNear(memory::address(0x36a190), sizeof *value)) Color;
    memory::redirect(memory::address(0x36a190) + 3, value);
}

// 0x36a270
void HurtColor::onDisable() {
    memory::patch(memory::address(0x36a190) + 3, std::span(reinterpret_cast<const std::uint8_t*>(&originalDisplacement), 4));
    memory::releaseNear(value);                                           // 0xb4b00
    value = nullptr;
}

// 0x36a340
void HurtColor::onFrame() {
    rainbowColor = ::rainbow();
    if (!value) return;
    *value = rainbow ? rainbowColor : color;
    value->a = opacity;
}
