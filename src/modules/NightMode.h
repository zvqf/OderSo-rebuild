#pragma once
#include "../core/ModuleManager.h"
#include "../core/HudModule.h"

// vtable 0x7ae210, constructor 0x27dfc0
class NightMode final : public Module {
public:

    NightMode();
    std::string getName() override;  // 1 0x27e1f0
    std::string getTranslationKey() override;  // 3 0x27e350
    void onEnable() override;  // 11 0x27e4e0
};
#if defined(_MSC_VER)
#endif
