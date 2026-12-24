#pragma once
#include "../core/HudModule.h"

// vtable 0x7bd760, constructor 0x4c3c30
class BetterTooltips final : public Module {
public:
    bool mapScale{};                              // 0x80
    bool mapPreview{};                            // 0x81
    bool rarity{};                                // 0x82
    bool damage{};                                // 0x83
    bool hungerBars{};                            // 0x84
    bool foodEffects{};                           // 0x85
    bool beehiveInfo{};                           // 0x86
    bool itemName{};                              // 0x87
    bool itemID{};                                // 0x88
    bool itemTagCount{};                          // 0x89
    std::byte _unk8A[6]{};
    std::int64_t mapId{};                         // 0x90
    EnumSetting hotbarTooltips{};                 // 0x98
    bool disableEnchantments{};                   // 0xB8
    bool replaceEnchantments{};                   // 0xB9

    BetterTooltips();
    std::string getName() override;  // 1 0x4c8db0
    std::string getTranslationKey() override;  // 3 0x4c8f20
    void onTooltip(void* a, void* b) override;  // 26 0x4cf3c0
};
#if defined(_MSC_VER)
ODERSO_OFFSET(BetterTooltips, mapScale, 0x80);
ODERSO_OFFSET(BetterTooltips, mapPreview, 0x81);
ODERSO_OFFSET(BetterTooltips, rarity, 0x82);
ODERSO_OFFSET(BetterTooltips, damage, 0x83);
ODERSO_OFFSET(BetterTooltips, hungerBars, 0x84);
ODERSO_OFFSET(BetterTooltips, foodEffects, 0x85);
ODERSO_OFFSET(BetterTooltips, beehiveInfo, 0x86);
ODERSO_OFFSET(BetterTooltips, itemName, 0x87);
ODERSO_OFFSET(BetterTooltips, itemID, 0x88);
ODERSO_OFFSET(BetterTooltips, itemTagCount, 0x89);
ODERSO_OFFSET(BetterTooltips, mapId, 0x90);
ODERSO_OFFSET(BetterTooltips, hotbarTooltips, 0x98);
ODERSO_OFFSET(BetterTooltips, disableEnchantments, 0xB8);
ODERSO_OFFSET(BetterTooltips, replaceEnchantments, 0xB9);
#endif
