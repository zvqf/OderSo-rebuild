#pragma once
#include "../core/HudModule.h"

// vtable 0x7b7d70, constructor 0x3c84f0
class ColorGrading final : public Module {
public:
    float saturation{};                           // 0x80
    float contrast{};                             // 0x84
    float brightness{};                           // 0x88
    float hue{};                                  // 0x8C

    ColorGrading();
    std::string getName() override;  // 1 0x3c9f20
    std::string getTranslationKey() override;  // 3 0x3ca080
};
#if defined(_MSC_VER)
ODERSO_OFFSET(ColorGrading, saturation, 0x80);
ODERSO_OFFSET(ColorGrading, contrast, 0x84);
ODERSO_OFFSET(ColorGrading, brightness, 0x88);
ODERSO_OFFSET(ColorGrading, hue, 0x8C);
#endif
