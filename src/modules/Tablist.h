#pragma once
#include "../core/HudModule.h"

// vtable 0x7bccd0, constructor 0x480dc0
class Tablist final : public Module {
public:
    EnumSetting font{};                           // 0x80
    bool shadow{};                                // 0xA0
    bool rainbowText{};                           // 0xA1
    std::byte _unkA2[2]{};
    Color textColor{};                            // 0xA4
    bool background{};                            // 0xB4
    std::byte _unkB5[3]{};
    Color backgroundColor{};                      // 0xB8
    bool outline{};                               // 0xC8
    std::byte _unkC9[3]{};
    float outlineSize{};                          // 0xCC
    Color outlineColor{};                         // 0xD0
    bool roundCorners{};                          // 0xE0
    std::byte _unkE1[3]{};
    float roundness{};                            // 0xE4
    float radius{};                               // 0xE8
    bool playerCount{};                           // 0xEC
    std::byte _unkED[3]{};
    int maxColumns{};                             // 0xF0
    int maxRows{};                                // 0xF4
    float textSize{};                             // 0xF8
    bool displayHeads{};                          // 0xFC
    bool isometricHeads{};                        // 0xFD

    Tablist();
    std::string getName() override;  // 1 0x487120
    bool isHold() override;  // 20 0x67ae0
};
#if defined(_MSC_VER)
ODERSO_OFFSET(Tablist, font, 0x80);
ODERSO_OFFSET(Tablist, shadow, 0xA0);
ODERSO_OFFSET(Tablist, rainbowText, 0xA1);
ODERSO_OFFSET(Tablist, textColor, 0xA4);
ODERSO_OFFSET(Tablist, background, 0xB4);
ODERSO_OFFSET(Tablist, backgroundColor, 0xB8);
ODERSO_OFFSET(Tablist, outline, 0xC8);
ODERSO_OFFSET(Tablist, outlineSize, 0xCC);
ODERSO_OFFSET(Tablist, outlineColor, 0xD0);
ODERSO_OFFSET(Tablist, roundCorners, 0xE0);
ODERSO_OFFSET(Tablist, roundness, 0xE4);
ODERSO_OFFSET(Tablist, radius, 0xE8);
ODERSO_OFFSET(Tablist, playerCount, 0xEC);
ODERSO_OFFSET(Tablist, maxColumns, 0xF0);
ODERSO_OFFSET(Tablist, maxRows, 0xF4);
ODERSO_OFFSET(Tablist, textSize, 0xF8);
ODERSO_OFFSET(Tablist, displayHeads, 0xFC);
ODERSO_OFFSET(Tablist, isometricHeads, 0xFD);
#endif
