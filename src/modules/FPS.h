#pragma once
#include "../core/HudModule.h"

// vtable 0x7b2430, constructor 0x2ddda0
class FPS final : public TextHudModule {
public:

    FPS();
    std::string getName() override;  // 1 0x2ddfa0
    std::string getTranslationKey() override;  // 3 0x2de0e0
    void initPosition() override;  // 39 0x2de240
    std::string getText() override;  // 45 0x2de280
};
#if defined(_MSC_VER)
#endif
