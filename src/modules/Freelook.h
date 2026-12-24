#pragma once
#include "../core/HudModule.h"

// vtable 0x7b2820, constructor 0x2e0800
class Freelook final : public Module {
public:
    float savedPitch{};                           // 0x80
    float savedYaw{};                             // 0x84
    float savedHeadYaw{};                         // 0x88
    bool hold{};                                  // 0x8C
    bool active{};                                // 0x8D
    std::byte _unk8E[2]{};
    Vec2 savedPlayerRotation{};                   // 0x90
    EnumSetting perspective{};                    // 0x98

    Freelook();
    std::string getName() override;  // 1 0x2e1860
    std::string getTranslationKey() override;  // 3 0x2e19b0
    void onTick() override;  // 8 0x2e1ca0
    void onEnable() override;  // 11 0x2e1b40
    void onDisable() override;  // 12 0x2e1c90
    bool isHold() override;  // 20 0x2e1e00
    void onSendPacket(void* packet, bool* cancel) override;  // 22 0x2e1e10
    void saveRotation();                          
};
#if defined(_MSC_VER)
ODERSO_OFFSET(Freelook, savedPitch, 0x80);
ODERSO_OFFSET(Freelook, savedYaw, 0x84);
ODERSO_OFFSET(Freelook, savedHeadYaw, 0x88);
ODERSO_OFFSET(Freelook, hold, 0x8C);
ODERSO_OFFSET(Freelook, active, 0x8D);
ODERSO_OFFSET(Freelook, savedPlayerRotation, 0x90);
ODERSO_OFFSET(Freelook, perspective, 0x98);
#endif
