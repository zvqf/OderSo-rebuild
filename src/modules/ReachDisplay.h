#pragma once
#include "../core/HudModule.h"

// vtable 0x7a86b0, constructor 0x1ad780
class ReachDisplay final : public TextHudModule {
public:
    float reach{};                                // 0x148
    int ticksSinceHit{};                          // 0x14C

    ReachDisplay();
    std::string getName() override;  // 1 0x1ad9b0
    std::string getTranslationKey() override;  // 3 0x1adb10
    void onTick() override;  // 8 0x1adcb0
    void onEnable() override;  // 11 0x1adca0
    void onAttack(void* target) override;  // 34 0x1add70
    void initPosition() override;  // 39 0x1ade60
    std::string getText() override;  // 45 0x1ae0a0
};
#if defined(_MSC_VER)
ODERSO_OFFSET(ReachDisplay, reach, 0x148);
ODERSO_OFFSET(ReachDisplay, ticksSinceHit, 0x14C);
#endif
