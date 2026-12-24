#pragma once
#include "../core/HudModule.h"

// vtable 0x7b2960, constructor 0x2e1e60
class Fullbright final : public Module {
public:
    float gamma{};                                // 0x80

    Fullbright();
    std::string getName() override;  // 1 0x2e25d0
    std::string getTranslationKey() override;  // 3 0x2e2740
};
#if defined(_MSC_VER)
ODERSO_OFFSET(Fullbright, gamma, 0x80);
#endif
