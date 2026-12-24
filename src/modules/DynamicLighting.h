#pragma once
#include "../core/HudModule.h"

// vtable 0x7b1d80, constructor 0x2b5390
class DynamicLighting final : public Module {
public:
    BlockPos lastBlock = {0, -500, 0};            // 0x80
    std::uint8_t lastLevel{};                     // 0x8C
    bool lit{};                                   // 0x8D
    std::uint8_t level{};                         // 0x8E

    DynamicLighting();
    std::string getName() override;  // 1 0x2b5600
    std::string getTranslationKey() override;  // 3 0x2b57a0
    void onTick() override;  // 8 0x2b5d20
    void onEnable() override;  // 11 0x2b5930
    void onDisable() override;  // 12 0x2b5960
};
#if defined(_MSC_VER)
ODERSO_OFFSET(DynamicLighting, lastBlock, 0x80);
ODERSO_OFFSET(DynamicLighting, lastLevel, 0x8C);
ODERSO_OFFSET(DynamicLighting, lit, 0x8D);
ODERSO_OFFSET(DynamicLighting, level, 0x8E);
#endif
