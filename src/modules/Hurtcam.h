#pragma once
#include "../core/HudModule.h"

// vtable 0x7b34d0, constructor 0x36a530
class Hurtcam final : public Module {
public:
    bool disable_{};                              // 0x80
    bool lastDisable{};                           // 0x81
    std::byte _unk82[2]{};
    float gameMultiplier = 0.008726646f;          // 0x84
    float multiplier{};                           // 0x88
    float lastMultiplier = -1.0f;                 // 0x8C
    bool invert{};                                // 0x90
    bool lastInvert{};                            // 0x91
    std::byte _unk92[2]{};
    int originalDisplacement{};                   // 0x94
    float* value{};                               // 0x98

    Hurtcam();
    std::string getName() override;  // 1 0x36b880
    std::string getTranslationKey() override;  // 3 0x36b9d0
    void onTick() override;  // 8 0x36be30
    void onEnable() override;  // 11 0x36bb70
    void onDisable() override;  // 12 0x36bd60
    std::vector<std::string> getAliases() override;  // 38 0x36bec0
};
#if defined(_MSC_VER)
ODERSO_OFFSET(Hurtcam, disable_, 0x80);
ODERSO_OFFSET(Hurtcam, lastDisable, 0x81);
ODERSO_OFFSET(Hurtcam, gameMultiplier, 0x84);
ODERSO_OFFSET(Hurtcam, multiplier, 0x88);
ODERSO_OFFSET(Hurtcam, lastMultiplier, 0x8C);
ODERSO_OFFSET(Hurtcam, invert, 0x90);
ODERSO_OFFSET(Hurtcam, lastInvert, 0x91);
ODERSO_OFFSET(Hurtcam, originalDisplacement, 0x94);
ODERSO_OFFSET(Hurtcam, value, 0x98);
#endif
