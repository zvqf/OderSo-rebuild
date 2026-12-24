#pragma once
#include "../core/HudModule.h"

// vtable 0x7bd920, constructor 0x4d02b0
class Biome final : public TextHudModule {
public:
    bool biomeColor{};                            // 0x148

    Biome();
    std::string getName() override;  // 1 0x4d0f50
    std::string getTranslationKey() override;  // 3 0x4d10a0
    void initPosition() override;  // 39 0x4d1210
    void render() override;  // 40 0x4d1250
    std::string getText() override;  // 45 0x4d1ab0
};
#if defined(_MSC_VER)
ODERSO_OFFSET(Biome, biomeColor, 0x148);
#endif
