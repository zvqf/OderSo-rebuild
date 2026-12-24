#pragma once
#include "../core/HudModule.h"

// vtable 0x7bd620, constructor 0x4c2900
class BetterGrass final : public Module {
public:
    int lastMode{};                               // 0x80
    std::byte _unk84[4]{};
    EnumSetting mode{};                           // 0x88

    BetterGrass();
    std::string getName() override;  // 1 0x4c3480
    std::string getTranslationKey() override;  // 3 0x4c35e0
    void onEnable() override;  // 11 0x4c3770
    void onDisable() override;  // 12 0x4c3910
    void onRenderLevel(void* ctx) override;  // 15 0x4c3a90
};
#if defined(_MSC_VER)
ODERSO_OFFSET(BetterGrass, lastMode, 0x80);
ODERSO_OFFSET(BetterGrass, mode, 0x88);
#endif
