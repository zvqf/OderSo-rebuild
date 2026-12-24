#pragma once
#include "../core/HudModule.h"

// vtable 0x7b8b70, constructor 0x3f4050
class DeathLogger final : public Module {
public:
    int _unk80{};                                 // 0x80
    bool createWaypoint{};                        // 0x84

    DeathLogger();
    std::string getName() override;  // 1 0x3f4810
    std::string getTranslationKey() override;  // 3 0x3f4970
    void onTick() override;  // 8 0x3f4b10
    void onEnable() override;  // 11 0x3f4b00
};
#if defined(_MSC_VER)
ODERSO_OFFSET(DeathLogger, _unk80, 0x80);
ODERSO_OFFSET(DeathLogger, createWaypoint, 0x84);
#endif
