#include "NoRender.h"
#include <algorithm>
#include <cmath>
#include <format>
#include "../core/Memory.h"
#include "../sdk/Game.h"
#include <span>

NoRender::NoRender() : Module(0, Category::Category0, XS("Prevents certain things from being rendered")) {
    addBool(XS("Entities"), XS("Disables rendering entities"), &entities, false);
    addBool(XS("Items"), XS("Disables rendering items"), &items, false);
    addBool(XS("Block Entities"), XS("Disables rendering block entities"), &blockEntities, false);
    addBool(XS("HUD"), XS("Disables rendering HUD"), &hud, false);
    addBool(XS("Particles"), XS("Disables rendering particles"), &particles, false);
    addBool(XS("Sky"), XS("Disables rendering sky"), &sky, false);
    addBool(XS("Weather"), XS("Disables rendering weather"), &weather, false);
    addBool(XS("PortalOverlay"), XS("Disables rendering portal overlay"), &portaloverlay, false);
    addBool(XS("Fire"), XS("Disables rendering fire overlay"), &fire, false);
    addBool(XS("Lightning"), XS("Disables rendering lightning by blocking packets adding them"), &lightning, false);
    addBool(XS("Fog"), XS("Disables rendering fog"), &fog, false);
}

// 0x283f50
std::string NoRender::getName() {
    return XS("NoRender");
}

// 0x2840a0
std::string NoRender::getTranslationKey() {
    return XS("mod.no_render.name");
}

// 0x286560
void NoRender::onDisable() {
    if (fireRemoved) { memory::patch(memory::address(0x25f710), std::span(saved()).first(5)); fireRemoved = false; }
    if (portalRemoved) { memory::patch(memory::address(0x286400), std::span(saved()).subspan(5)); portalRemoved = false; }
    // The six game options stored at 0x80..0xA8 get their default value back.
    for (int i = 0; i < 6; ++i) sdk::resetBoolOption(options[i]);
}

// 0x285b90
void NoRender::onRenderLevel(void* ctx) {
    static constexpr int ids[] = {0x116, 0x115, 0x11A, 0x117, 0x118, 0x119};
    for (int i = 0; i < 6; ++i) options[i] = sdk::findOption(ids[i]);
    static const bool backedUp = [] {                            // once and for all, before the first write
        memory::backup(memory::address(0x25f710), std::span(saved()).first(5));
        memory::backup(memory::address(0x286400), std::span(saved()).subspan(5));
        return true;
    }();
    (void)backedUp;
    const auto apply = [](std::uint32_t site, std::span<const std::uint8_t> original, bool wanted, bool& removed) {
        if (wanted == removed) return;
        if (wanted) memory::nop(memory::address(site), 5); else memory::patch(memory::address(site), original);
        removed = wanted;
    };
    apply(0x25f710, std::span(saved()).first(5), fire, fireRemoved);
    apply(0x286400, std::span(saved()).subspan(5), portaloverlay, portalRemoved);
    const bool wanted[] = {blockEntities, entities, hud, particles, sky, weather};
    for (int i = 0; i < 6; ++i)
        if (const bool* value = sdk::boolOption(options[i]); value && *value != wanted[i]) sdk::setBoolOption(ids[i], wanted[i]);
}

// 0x2864e0
void NoRender::onReceivePacket(void* packet, bool* cancel) {
    // AddActor (0x0D) of a lightning bolt
    if (lightning && sdk::getPacketId(packet) == 0x0D && sdk::at<std::string>(packet, 0xB8) == "lightning_bolt") *cancel = true;
}

// 0x284230
std::vector<std::string> NoRender::getAliases() {
    return {XS("noentities"), XS("noitems"), XS("noblockentities"), XS("noparticles"), XS("noparticles"), XS("noweather"), XS("noweather"), XS("noportaloverlay"), XS("nolighting"), XS("nolighting"), XS("nofog")};
}

std::array<std::uint8_t, 10>& NoRender::saved() {
    static std::array<std::uint8_t, 10> b{};
    return b;
}
