#pragma once
#include "../core/HudModule.h"

// vtable 0x7b7840, constructor 0x3a5b10
class CinematicCamera final : public Module {
public:
    float sensitivityMultiplier{};                // 0x80

    CinematicCamera();
    std::string getName() override;  // 1 0x3a62b0
    std::string getTranslationKey() override;  // 3 0x3a6450
};
#if defined(_MSC_VER)
ODERSO_OFFSET(CinematicCamera, sensitivityMultiplier, 0x80);
#endif
