#pragma once
#include "../core/HudModule.h"

// vtable 0x7ad680, constructor 0x25d2f0
class LowBob final : public Module {
public:
    int originalDisplacement{};                   // 0x80
    std::byte _unk84[4]{};
    float* value{};                               // 0x88

    LowBob();
    std::string getName() override;  // 1 0x25d590
    std::string getTranslationKey() override;  // 3 0x25d6f0
    void onEnable() override;  // 11 0x25d890
    void onDisable() override;  // 12 0x25dd70
    std::vector<std::string> getAliases() override;  // 38 0x25de40
};
#if defined(_MSC_VER)
ODERSO_OFFSET(LowBob, originalDisplacement, 0x80);
ODERSO_OFFSET(LowBob, value, 0x88);
#endif
