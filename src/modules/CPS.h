#pragma once
#include "../core/HudModule.h"

// vtable 0x7b72e0, constructor 0x3993f0
class CPS final : public TextHudModule {
public:
    bool rightCPS{};                              // 0x148
    std::byte _unk149[7]{};
    EnumSetting separator{};                      // 0x150

    CPS();
    std::string getName() override;  // 1 0x39a190
    std::string getTranslationKey() override;  // 3 0x39a2d0
    void initPosition() override;  // 39 0x39a430
    std::string getText() override;  // 45 0x39a470
};
#if defined(_MSC_VER)
ODERSO_OFFSET(CPS, rightCPS, 0x148);
ODERSO_OFFSET(CPS, separator, 0x150);
#endif
