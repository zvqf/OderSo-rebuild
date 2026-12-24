#pragma once
#include <array>
#include "../core/HudModule.h"

// vtable 0x7a9940, constructor 0x214a30
class Swing final : public Module {
public:
    bool swordAnimations{};                       // 0x80
    std::byte _unk81[7]{};
    EnumSetting mode{};                           // 0x88
    bool blockhit{};                              // 0xA8
    bool customAttackSwingSpeed{};                // 0xA9
    bool trackingSwing{};                         // 0xAA
    bool ignoreEffects{};                         // 0xAB
    float swingSpeed{};                           // 0xAC
    bool swinging{};                              // 0xB0
    std::byte _unkB1[3]{};
    float swingTicks{};                           // 0xB4

    Swing();
    std::string getName() override;  // 1 0x217820
    std::string getTranslationKey() override;  // 3 0x217970
    void onTick() override;  // 8 0x217e30
    void onEnable() override;  // 11 0x217ae0
    void onDisable() override;  // 12 0x2182a0
    void onSendPacket(void* packet, bool* cancel) override;  // 22 0x218430
    static std::array<std::uint8_t, 0x1C>& savedSwing();// 0x976b70
    static std::array<std::uint8_t, 8>& savedDuration();// 0x976b8c
    static bool& patchedSwing();                  // 0x976b94
    static bool& patchedDuration();               // 0x976b95
};
#if defined(_MSC_VER)
ODERSO_OFFSET(Swing, swordAnimations, 0x80);
ODERSO_OFFSET(Swing, mode, 0x88);
ODERSO_OFFSET(Swing, blockhit, 0xA8);
ODERSO_OFFSET(Swing, customAttackSwingSpeed, 0xA9);
ODERSO_OFFSET(Swing, trackingSwing, 0xAA);
ODERSO_OFFSET(Swing, ignoreEffects, 0xAB);
ODERSO_OFFSET(Swing, swingSpeed, 0xAC);
ODERSO_OFFSET(Swing, swinging, 0xB0);
ODERSO_OFFSET(Swing, swingTicks, 0xB4);
#endif
