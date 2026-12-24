#pragma once
#include <array>
#include "../core/HudModule.h"

// vtable 0x7ad7c0, constructor 0x25e0c0
class LowFire final : public Module {
public:
    bool nofire{};                                // 0x80
    std::byte _unk81[3]{};
    float height{};                               // 0x84

    LowFire();
    std::string getName() override;  // 1 0x25ee00
    std::string getTranslationKey() override;  // 3 0x25ef50
    void onTick() override;  // 8 0x25f8c0
    void onEnable() override;  // 11 0x25f2c0
    void onDisable() override;  // 12 0x25f7f0
    static std::array<std::uint8_t, 5>& saved();  // 0x976cf4
    static bool& removed();                       // 0x976d2c
};
#if defined(_MSC_VER)
ODERSO_OFFSET(LowFire, nofire, 0x80);
ODERSO_OFFSET(LowFire, height, 0x84);
#endif
