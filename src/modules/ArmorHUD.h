#pragma once
#include "../sdk/Game.h"
#include "../core/HudModule.h"

// vtable 0x7bcf50, constructor 0x4aebc0
class ArmorHUD final : public HudModule {
public:
    EnumSetting font{};                           // 0xB0
    float size{};                                 // 0xD0
    bool slotBackground{};                        // 0xD4
    std::byte _unkD5[3]{};
    float padding{};                              // 0xD8
    bool ignoreEmptySlots{};                      // 0xDC
    std::byte _unkDD[3]{};
    EnumSetting orientation{};                    // 0xE0
    bool armor{};                                 // 0x100
    bool mainHand{};                              // 0x101
    bool offhand{};                               // 0x102
    std::byte _unk103[5]{};
    EnumSetting durabilityDisplay{};              // 0x108
    bool damageBar{};                             // 0x128
    std::byte _unk129[3]{};
    Vec2 lastSize = {10, 10};                     // 0x12C

    ArmorHUD();
    std::string getName() override;  // 1 0x4b3b20
    std::string getTranslationKey() override;  // 3 0x4b3c70
    void initPosition() override;  // 39 0x4b3e00
    void render() override;  // 40 0x4b7b70
    void renderInEditor(bool selected) override;  // 41 0x4b8330
    Vec2 getSize() override;  // 42 0x4b9880
    void renderSlot(const sdk::ItemStack* item, float x, float y, const char* placeholder);// 0x4b4040
    void renderSlots(bool editor);                
};
#if defined(_MSC_VER)
ODERSO_OFFSET(ArmorHUD, font, 0xB0);
ODERSO_OFFSET(ArmorHUD, size, 0xD0);
ODERSO_OFFSET(ArmorHUD, slotBackground, 0xD4);
ODERSO_OFFSET(ArmorHUD, padding, 0xD8);
ODERSO_OFFSET(ArmorHUD, ignoreEmptySlots, 0xDC);
ODERSO_OFFSET(ArmorHUD, orientation, 0xE0);
ODERSO_OFFSET(ArmorHUD, armor, 0x100);
ODERSO_OFFSET(ArmorHUD, mainHand, 0x101);
ODERSO_OFFSET(ArmorHUD, offhand, 0x102);
ODERSO_OFFSET(ArmorHUD, durabilityDisplay, 0x108);
ODERSO_OFFSET(ArmorHUD, damageBar, 0x128);
ODERSO_OFFSET(ArmorHUD, lastSize, 0x12C);
#endif
