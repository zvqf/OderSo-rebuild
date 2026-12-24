#pragma once
#include "../core/HudModule.h"

// vtable 0x7adbd0, constructor 0x26cac0
class ModernKeyHandling final : public Module {
public:
    bool savedModern{};                           // 0x80
    bool gameHasInput{};                          // 0x81

    ModernKeyHandling();
    std::string getName() override;  // 1 0x26cd30
    std::string getTranslationKey() override;  // 3 0x26cec0
    void onEnable() override;  // 11 0x26d050
    void onFrame() override;  // 13 0x26d130
    void vf36() override;  // 36 0x18fcd0
};
#if defined(_MSC_VER)
ODERSO_OFFSET(ModernKeyHandling, savedModern, 0x80);
ODERSO_OFFSET(ModernKeyHandling, gameHasInput, 0x81);
#endif
