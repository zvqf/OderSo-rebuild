#pragma once
#include "../core/HudModule.h"

// vtable 0x7a8970, constructor 0x1b4460
class Requeue final : public Module {
public:

    Requeue();
    std::string getName() override;  // 1 0x1b46d0
    std::string getTranslationKey() override;  // 3 0x1b4820
    void onEnable() override;  // 11 0x1b49c0
};
#if defined(_MSC_VER)
#endif
