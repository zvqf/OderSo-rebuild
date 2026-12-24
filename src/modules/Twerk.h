#pragma once
#include "../core/HudModule.h"

// vtable 0x7aa400, constructor 0x223480
class Twerk final : public Module {
public:
    int tick{};                                   // 0x80
    int delay{};                                  // 0x84

    Twerk();
    std::string getName() override;  // 1 0x223b60
    std::string getTranslationKey() override;  // 3 0x223cb0
    void onTick() override;  // 8 0x223f80
    void onDisable() override;  // 12 0x223e20
};
#if defined(_MSC_VER)
ODERSO_OFFSET(Twerk, tick, 0x80);
ODERSO_OFFSET(Twerk, delay, 0x84);
#endif
