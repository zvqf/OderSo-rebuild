#pragma once
#include "../core/HudModule.h"

// vtable 0x7a9a80, constructor 0x218470
class TNTTimer final : public Module {
public:
    bool timeOnly{};                              // 0x80

    TNTTimer();
    std::string getName() override;  // 1 0x218c30
    std::string getTranslationKey() override;  // 3 0x218d80
};
#if defined(_MSC_VER)
ODERSO_OFFSET(TNTTimer, timeOnly, 0x80);
#endif
