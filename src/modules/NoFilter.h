#pragma once
#include "../core/HudModule.h"

// vtable 0x7ae490, constructor 0x27fb80
class NoFilter final : public Module {
public:

    NoFilter();
    std::string getName() override;  // 1 0x27fdf0
    std::string getTranslationKey() override;  // 3 0x27ff40
    void onEnable() override;  // 11 0x2800d0
    void onDisable() override;  // 12 0x2800f0
};
#if defined(_MSC_VER)
#endif
