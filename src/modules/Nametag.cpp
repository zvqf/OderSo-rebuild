#include "Nametag.h"
#include <algorithm>
#include <cmath>
#include <format>
#include "../core/Memory.h"
#include "../sdk/Game.h"

Nametag::Nametag() : Module(0, Category::Category0, XS("Modifies nametags")) {
    addBool(XS("Third person"), XS("Displays your own nametag in third person"), &thirdPerson, true);
    addBool(XS("Ignore F1"), XS("Ignores the hide HUD option"), &ignoreF1, false);
    addBool(XS("Always show entity tag"), XS("Always displays nametags of entities, even if they aren't looked at"), &alwaysShowEntityTag, false);
    addBool(XS("Adjust Y offset"), XS("Whether the Y position of nametags should have an offset or not"), &adjustYOffset, false);
    addFloat(XS("Y offset"), XS("Y offset of Y position of nametags"), &yOffset, 0.0f, -0.5f, 0.5f, [this] { return adjustYOffset; });
    addBool(XS("Custom text color"), XS("Modifies the nametag text color"), &customTextColor, false);
    addColor(XS("Text color"), XS(""), &textColor, Color{1.0f, 1.0f, 1.0f, 1.0f}, [this] { return customTextColor; });
    addBool(XS("Text shadow"), XS("Renders a shadow behind the nametag text"), &textShadow, false, {}, true);
    addBool(XS("No background"), XS("Disables the nametag background"), &noBackground, false);
    addBool(XS("Custom background color"), XS("Modifies the nametag background color"), &customBackgroundColor, false, [this] { return !noBackground; });
    addColor(XS("Background color"), XS(""), &backgroundColor, Color{1.0f, 1.0f, 1.0f, 1.0f}, [this] { return customBackgroundColor; });
}

// 0x279860
std::string Nametag::getName() {
    return XS("Nametag");
}

// 0x2799b0
std::string Nametag::getTranslationKey() {
    return XS("mod.nametag.name");
}

// 0x27a930
void Nametag::onTick() {
    const bool third = sdk::backend().cameraMode != 0;    // 0x166860
    auto& on = applied();
    if (!third || on[0] != thirdPerson) {
        on[0] = third && thirdPerson;
        on[0] ? remove(0) : restore(0);
    }
    if (on[1] != alwaysShowEntityTag) { on[1] = alwaysShowEntityTag; on[1] ? remove(1) : restore(1); }
    if (on[2] != noBackground) {
        on[2] = noBackground;
        for (int i = 2; i < 6; ++i) on[2] ? remove(i) : restore(i);
    }
    if (on[3] == ignoreF1) return;
    on[3] = ignoreF1;
    if (!on[3]) { restore(6); restore(7); return; }
    remove(6);
    static constexpr std::uint8_t alwaysTrue[] = {0xB0, 0x01};
    std::size_t n;
    memory::patch(site(7, n), alwaysTrue);
}

// 0x279b50
void Nametag::onEnable() {
    applied() = {};
    for (int i = 0; i < 8; ++i) {
        std::size_t n;
        const std::uintptr_t at = site(i, n);
        memory::backup(at, std::span(saved()[i]).first(n));
    }
}

// 0x27ab70
void Nametag::onDisable() {
    for (int i = 0; i < 8; ++i) restore(i);
}

std::array<std::array<std::uint8_t, 6>, 8>& Nametag::saved() {
    static std::array<std::array<std::uint8_t, 6>, 8> b{};
    return b;
}

std::array<bool, 4>& Nametag::applied() {
    static std::array<bool, 4> b{};
    return b;
}

std::uintptr_t Nametag::site(int i, std::size_t& size) {
    struct Site { std::uint32_t rva; int offset; std::size_t size; };
    static constexpr Site sites[] = {{0x27a230, 0, 2}, {0x27a310, 0, 6}, {0x27a3f0, 0, 5}, {0x27a4d0, 6, 5}, {0x27a5b0, 0, 5}, {0x27a690, 6, 5}, {0x27a770, 0, 6}, {0x27a850, 0, 2}};
    size = sites[i].size;
    return memory::address(sites[i].rva) + sites[i].offset;
}

void Nametag::restore(int i) {
    std::size_t n;
    const std::uintptr_t at = site(i, n);
    memory::patch(at, std::span(saved()[i]).first(n));
}

void Nametag::remove(int i) {
    std::size_t n;
    const std::uintptr_t at = site(i, n);
    memory::nop(at, n);
}
