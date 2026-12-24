#pragma once
#include "../core/HudModule.h"

// vtable 0x7b3390, constructor 0x368640
class HurtColor final : public Module {
public:
    int originalDisplacement{};                   // 0x80
    std::byte _unk84[4]{};
    Color* value{};                               // 0x88
    bool rainbow{};                               // 0x90
    bool armor{};                                 // 0x91
    std::byte _unk92[2]{};
    Color color{};                                // 0x94
    Color rainbowColor = {0, 0, 0, 1};            // 0xA4
    float opacity{};                              // 0xB4

    HurtColor();
    std::string getName() override;  // 1 0x369db0
    std::string getTranslationKey() override;  // 3 0x369f10
    void onEnable() override;  // 11 0x36a0a0
    void onDisable() override;  // 12 0x36a270
    void onFrame() override;  // 13 0x36a340
};
#if defined(_MSC_VER)
ODERSO_OFFSET(HurtColor, originalDisplacement, 0x80);
ODERSO_OFFSET(HurtColor, value, 0x88);
ODERSO_OFFSET(HurtColor, rainbow, 0x90);
ODERSO_OFFSET(HurtColor, armor, 0x91);
ODERSO_OFFSET(HurtColor, color, 0x94);
ODERSO_OFFSET(HurtColor, rainbowColor, 0xA4);
ODERSO_OFFSET(HurtColor, opacity, 0xB4);
#endif
