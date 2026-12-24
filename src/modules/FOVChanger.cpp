#include "FOVChanger.h"
#include <algorithm>
#include <cmath>
#include <format>
#include "../core/Memory.h"
#include "../sdk/Game.h"

FOVChanger::FOVChanger() : Module(0, Category::Category0, XS("Changes the field of view setting outside of it's normal bounds")) {
    addFloat(XS("FOV"), XS(""), &fov, 60.0f, 0.009999999776482582f, 160.0f);
}

// 0x2dd5e0
std::string FOVChanger::getName() {
    return XS("FOVChanger");
}

// 0x2dd750
std::string FOVChanger::getTranslationKey() {
    return XS("mod.fov_changer.name");
}

// 0x2ddd50
void FOVChanger::onTick() {
    sdk::FloatOption& o = sdk::getFloatOption(0x2F);
    o.value = fov;
    o.min = 0.01f;
    o.max = 160.0f;
}

// 0x2dd8e0
void FOVChanger::onEnable() {
    savedFov = sdk::getFloatOption(0x2F).value;
    const std::uintptr_t at = memory::address(0x2ddab0);
    memory::backup(at, std::span(saved()).first(8));
    memory::nop(at, 8);
    memory::backup(at + 0x1E, std::span(saved()).subspan(8));
    static constexpr std::uint8_t code[] = {0x0F, 0x28, 0xF7};
    memory::patch(at + 0x1E, code);
}

// 0x2ddb90
void FOVChanger::onDisable() {
    sdk::FloatOption& o = sdk::getFloatOption(0x2F);
    o.min = 30.0f;
    o.max = 110.0f;
    o.value = savedFov < 30.0f || savedFov > 110.0f ? o.defaultValue : savedFov;
    const std::uintptr_t at = memory::address(0x2ddab0);
    memory::patch(at, std::span(saved()).first(8));
    memory::patch(at + 0x1E, std::span(saved()).subspan(8));
}

std::array<std::uint8_t, 11>& FOVChanger::saved() {
    static std::array<std::uint8_t, 11> b{};
    return b;
}
