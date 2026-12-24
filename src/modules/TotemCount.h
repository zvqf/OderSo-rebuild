#pragma once
#include "../core/HudModule.h"

// vtable 0x7aa290, constructor 0x222160
class TotemCount final : public TextHudModule {
public:
    int count{};                                  // 0x148
    int tick{};                                   // 0x14C

    TotemCount();
    std::string getName() override;  // 1 0x2223c0
    std::string getTranslationKey() override;  // 3 0x222530
    void onTick() override;  // 8 0x2226c0
    void initPosition() override;  // 39 0x222d30
    std::string getText() override;  // 45 0x222d70
};
#if defined(_MSC_VER)
ODERSO_OFFSET(TotemCount, count, 0x148);
ODERSO_OFFSET(TotemCount, tick, 0x14C);
#endif
