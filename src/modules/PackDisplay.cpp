#include "PackDisplay.h"
#include <algorithm>
#include <cmath>
#include <format>
#include "../core/Memory.h"
#include "../sdk/Game.h"
#include "../core/ModuleManager.h"
#include "ClickGui.h"

PackDisplay::PackDisplay() : HudModule(0, Category::Category0, XS("Displays applied texture packs")) {
    font.add(XS("Noto Sans"), 0).add(XS("Mojangles"), 1);
    addEnum(XS("Font"), XS(""), &font, 0);
    addBool(XS("No background"), XS("Disables the background"), &noBackground, false);
    addFloat(XS("Size"), XS(""), &size, 1.0f, 0.5f, 2.0f);
    addBool(XS("Switch pack"), XS("Switches packs inside of the pack display"), &switchPack, true);
    addInt(XS("Switch delay"), XS("Delay between switching the currently displayed pack (only works if multiple packs are enabled)"), &switchDelay, 100, 40, 20, [this] { return switchPack; });
}

// 0x28cbe0
std::string PackDisplay::getName() {
    return XS("PackDisplay");
}

// 0x28cd40
std::string PackDisplay::getTranslationKey() {
    return XS("mod.pack_display.name");
}

// 0x28d070
void PackDisplay::onTick() {
    if (++tick != switchDelay) return;
    tick = 0;
    if (++packIndex >= sdk::backend().activePackCount) packIndex = 0;
}

// 0x28ced0
void PackDisplay::onFrame() {
    if (!sdk::getLocalPlayer()) icons.clear();
}

// 0x290400
void PackDisplay::initPosition() {
    if (x != -1.0f || y != -1.0f) return;
    x = 182.0f;
    y = 26.0f;
    anchor.selected = 3;
}

// 0x290690
void PackDisplay::render() {
    const sdk::Backend& game = sdk::backend();
    if (!sdk::getLocalPlayer() || game.activePacks.empty()) return;
    if (std::size_t(packIndex) >= game.activePacks.size()) packIndex = 0;
    const std::size_t index = switchPack ? std::size_t(packIndex) : 0;
    std::string name = game.activePacks.at(index);
    const sdk::PackInfo info = index < game.packInfos.size() ? game.packInfos[index] : sdk::PackInfo{};
    if (name == XS("pack.name") && game.packName) {             // translated name: it is in the pack's files
        const std::string translated = game.packName(info.folder);
        if (!translated.empty()) name = translated;
    }
    if (name.size() > 40) name.resize(40);
    sdk::draw::tint({1, 1, 1, 1});
    const Vec2 at = getPosition(x, y);
    const auto* menu = dynamic_cast<ClickGui*>(ModuleManager::instance->find("ClickGui"));
    const float height = size * 24.0f, icon = size * 16.0f, gap = size * 4.0f;
    if (!noBackground)
        sdk::draw::rounded(at, {sdk::getTextWidth(name, size, fontId()) + size * 10.0f + icon, height}, menu ? menu->roundingSmoothness : 0.0f, {0, 0, 0, 0.75f}, 4.2f);
    sdk::draw::imageFile(info.icon, {at.x + gap, at.y + gap}, {icon, icon});
    sdk::drawText({at.x + gap + gap + icon, height * 0.5f + at.y - sdk::getTextHeight(size, fontId()) * 0.5f}, name, {1, 1, 1, 1}, size, fontId(), true);
}

// 0x291700
Vec2 PackDisplay::getSize() {
    const auto& packs = sdk::backend().activePacks;
    if (!sdk::getLocalPlayer() || packs.empty()) return {10.0f, size * 24.0f};
    std::string name = packs.at(packIndex);
    if (name.size() > 40) name.resize(40);
    return {size * 10.0f + size * 16.0f + sdk::getTextWidth(name, size, fontId()), size * 24.0f};
}

int PackDisplay::fontId() const {
    return font.selected == 1 ? 6 : 7;
}
