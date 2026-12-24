#pragma once
#include "../core/HudModule.h"

// vtable 0x7aec70, constructor 0x2947f0
class ParticleMultiplier final : public Module {
public:
    int multiplier{};                             // 0x80

    ParticleMultiplier();
    std::string getName() override;  // 1 0x294f30
    std::string getTranslationKey() override;  // 3 0x2950c0
};
#if defined(_MSC_VER)
ODERSO_OFFSET(ParticleMultiplier, multiplier, 0x80);
#endif
