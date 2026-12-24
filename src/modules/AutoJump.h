#pragma once
#include "../core/HudModule.h"

// vtable 0x7bd370, constructor 0x4c1160
class AutoJump final : public Module {
public:

    AutoJump();
    std::string getName() override;  // 1 0x4c1380
    std::string getTranslationKey() override;  // 3 0x4c14d0
    void onTick() override;  // 8 0x4c1660
    void onDisable() override;  // 12 0x4c1700
};
#if defined(_MSC_VER)
#endif
