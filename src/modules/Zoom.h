#pragma once
#include "../core/HudModule.h"

// vtable 0x7a67b0, constructor 0x1897d0
class Zoom final : public Module {
public:
    bool hold{};                                  // 0x80
    std::byte _unk81[3]{};
    float strength{};                             // 0x84
    bool playSoundOnToggle{};                     // 0x88
    bool animation{};                             // 0x89
    bool animationOnDisable{};                    // 0x8A
    std::byte _unk8B[1]{};
    float animationSpeed{};                       // 0x8C
    bool scroll{};                                // 0x90
    bool playSoundOnScroll{};                     // 0x91
    std::byte _unk92[2]{};
    float scrollSensitivity{};                    // 0x94
    float scrollOffset{};                         // 0x98
    float target{};                               // 0x9C
    float previousTarget{};                       // 0xA0
    bool hideHand{};                              // 0xA4
    bool smoothCamera{};                          // 0xA5
    std::byte _unkA6[2]{};
    float cameraSensitivityMultiplier{};          // 0xA8
    bool adjustCameraSensitivity{};               // 0xAC
    std::byte _unkAD[3]{};
    float current = 0.5f;                         // 0xB0
    bool disabling{};                             // 0xB4

    Zoom();
    std::string getName() override;  // 1 0x18e4b0
    std::string getTranslationKey() override;  // 3 0x18e5f0
    void onKey(int k, bool down) override;  // 9 0x18ff90
    void onEnable() override;  // 11 0x18e770
    void onDisable() override;  // 12 0x18eaf0
    void onFrame() override;  // 13 0x18ede0
    bool isHold() override;  // 20 0x18e760
    void onScroll(bool down, bool* cancel) override;  // 28 0x18fce0
    void onMouseButton(int button, bool down) override;  // 30 0x1909a0
    void onControllerButton(int button, bool down) override;  // 32 0x1912e0
    void vf36() override;  // 36 0x18fcd0
};
#if defined(_MSC_VER)
ODERSO_OFFSET(Zoom, hold, 0x80);
ODERSO_OFFSET(Zoom, strength, 0x84);
ODERSO_OFFSET(Zoom, playSoundOnToggle, 0x88);
ODERSO_OFFSET(Zoom, animation, 0x89);
ODERSO_OFFSET(Zoom, animationOnDisable, 0x8A);
ODERSO_OFFSET(Zoom, animationSpeed, 0x8C);
ODERSO_OFFSET(Zoom, scroll, 0x90);
ODERSO_OFFSET(Zoom, playSoundOnScroll, 0x91);
ODERSO_OFFSET(Zoom, scrollSensitivity, 0x94);
ODERSO_OFFSET(Zoom, scrollOffset, 0x98);
ODERSO_OFFSET(Zoom, target, 0x9C);
ODERSO_OFFSET(Zoom, previousTarget, 0xA0);
ODERSO_OFFSET(Zoom, hideHand, 0xA4);
ODERSO_OFFSET(Zoom, smoothCamera, 0xA5);
ODERSO_OFFSET(Zoom, cameraSensitivityMultiplier, 0xA8);
ODERSO_OFFSET(Zoom, adjustCameraSensitivity, 0xAC);
ODERSO_OFFSET(Zoom, current, 0xB0);
ODERSO_OFFSET(Zoom, disabling, 0xB4);
#endif
