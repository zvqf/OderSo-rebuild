#pragma once
#include <array>
#include "../core/HudModule.h"

// vtable 0x7ae5d0, constructor 0x280110
class NoRender final : public Module {
public:
    std::array<void*, 6> options{};               // 0x80
    bool fireRemoved{};                           // 0xB0
    bool portalRemoved{};                         // 0xB1
    bool entities{};                              // 0xB2
    bool items{};                                 // 0xB3
    bool blockEntities{};                         // 0xB4
    bool hud{};                                   // 0xB5
    bool particles{};                             // 0xB6
    bool sky{};                                   // 0xB7
    bool weather{};                               // 0xB8
    bool portaloverlay{};                         // 0xB9
    bool fire{};                                  // 0xBA
    bool lightning{};                             // 0xBB
    bool fog{};                                   // 0xBC

    NoRender();
    std::string getName() override;  // 1 0x283f50
    std::string getTranslationKey() override;  // 3 0x2840a0
    void onDisable() override;  // 12 0x286560
    void onRenderLevel(void* ctx) override;  // 15 0x285b90
    void onReceivePacket(void* packet, bool* cancel) override;  // 23 0x2864e0
    std::vector<std::string> getAliases() override;  // 38 0x284230
    static std::array<std::uint8_t, 10>& saved(); // 0x976e86
};
#if defined(_MSC_VER)
ODERSO_OFFSET(NoRender, options, 0x80);
ODERSO_OFFSET(NoRender, fireRemoved, 0xB0);
ODERSO_OFFSET(NoRender, portalRemoved, 0xB1);
ODERSO_OFFSET(NoRender, entities, 0xB2);
ODERSO_OFFSET(NoRender, items, 0xB3);
ODERSO_OFFSET(NoRender, blockEntities, 0xB4);
ODERSO_OFFSET(NoRender, hud, 0xB5);
ODERSO_OFFSET(NoRender, particles, 0xB6);
ODERSO_OFFSET(NoRender, sky, 0xB7);
ODERSO_OFFSET(NoRender, weather, 0xB8);
ODERSO_OFFSET(NoRender, portaloverlay, 0xB9);
ODERSO_OFFSET(NoRender, fire, 0xBA);
ODERSO_OFFSET(NoRender, lightning, 0xBB);
ODERSO_OFFSET(NoRender, fog, 0xBC);
#endif
