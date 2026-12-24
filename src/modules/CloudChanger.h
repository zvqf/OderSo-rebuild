#pragma once
#include "../core/HudModule.h"

// vtable 0x7b7c30, constructor 0x3c5890
class CloudChanger final : public Module {
public:
    bool rainbow{};                               // 0x80
    std::byte _unk81[3]{};
    Color color{};                                // 0x84
    float opacity{};                              // 0x94
    bool disable_{};                              // 0x98
    bool changeColors{};                          // 0x99
    bool changeHeight{};                          // 0x9A
    std::byte _unk9B[1]{};
    float heightModifier{};                       // 0x9C

    CloudChanger();
    std::string getName() override;  // 1 0x3c8040
    std::string getTranslationKey() override;  // 3 0x3c81a0
};
#if defined(_MSC_VER)
ODERSO_OFFSET(CloudChanger, rainbow, 0x80);
ODERSO_OFFSET(CloudChanger, color, 0x84);
ODERSO_OFFSET(CloudChanger, opacity, 0x94);
ODERSO_OFFSET(CloudChanger, disable_, 0x98);
ODERSO_OFFSET(CloudChanger, changeColors, 0x99);
ODERSO_OFFSET(CloudChanger, changeHeight, 0x9A);
ODERSO_OFFSET(CloudChanger, heightModifier, 0x9C);
#endif
