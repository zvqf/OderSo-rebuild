#pragma once
#include <array>
#include "../core/HudModule.h"

// vtable 0x7b3750, constructor 0x36fc10
class Keystrokes final : public HudModule {
public:
    EnumSetting font{};                           // 0xB0
    bool shadow{};                                // 0xD0
    bool rainbowText{};                           // 0xD1
    std::byte _unkD2[2]{};
    Color textColor{};                            // 0xD4
    Color rainbowColor = {1, 1, 1, 1};            // 0xE4
    float size{};                                 // 0xF4
    float horizontalPadding{};                    // 0xF8
    float verticalPadding{};                      // 0xFC
    float smoothness{};                           // 0x100
    float radius{};                               // 0x104
    bool animation{};                             // 0x108
    std::byte _unk109[3]{};
    float animationSpeed{};                       // 0x10C
    Color pressed{};                              // 0x110
    Color unpressed{};                            // 0x120
    bool jump{};                                  // 0x130
    std::byte _unk131[3]{};
    float jumpWidth{};                            // 0x134
    float jumpHeight{};                           // 0x138
    bool sneak{};                                 // 0x13C
    bool mouse{};                                 // 0x13D
    bool leftCPS{};                               // 0x13E
    bool rightCPS{};                              // 0x13F
    std::array<Color, 8> keyColors{};             // 0x140

    Keystrokes();
    std::string getName() override;  // 1 0x3769c0
    std::string getTranslationKey() override;  // 3 0x376b30
    void onEnable() override;  // 11 0x376cc0
    void initPosition() override;  // 39 0x377a00
    void render() override;  // 40 0x377c40
    Vec2 getSize() override;  // 42 0x378460
    void drawKey(int k, int slot, Vec2 at, Vec2 s);// 0x376ed0
    void drawButton(int button, int slot, Vec2 at, Vec2 s);// 0x377310
};
#if defined(_MSC_VER)
ODERSO_OFFSET(Keystrokes, font, 0xB0);
ODERSO_OFFSET(Keystrokes, shadow, 0xD0);
ODERSO_OFFSET(Keystrokes, rainbowText, 0xD1);
ODERSO_OFFSET(Keystrokes, textColor, 0xD4);
ODERSO_OFFSET(Keystrokes, rainbowColor, 0xE4);
ODERSO_OFFSET(Keystrokes, size, 0xF4);
ODERSO_OFFSET(Keystrokes, horizontalPadding, 0xF8);
ODERSO_OFFSET(Keystrokes, verticalPadding, 0xFC);
ODERSO_OFFSET(Keystrokes, smoothness, 0x100);
ODERSO_OFFSET(Keystrokes, radius, 0x104);
ODERSO_OFFSET(Keystrokes, animation, 0x108);
ODERSO_OFFSET(Keystrokes, animationSpeed, 0x10C);
ODERSO_OFFSET(Keystrokes, pressed, 0x110);
ODERSO_OFFSET(Keystrokes, unpressed, 0x120);
ODERSO_OFFSET(Keystrokes, jump, 0x130);
ODERSO_OFFSET(Keystrokes, jumpWidth, 0x134);
ODERSO_OFFSET(Keystrokes, jumpHeight, 0x138);
ODERSO_OFFSET(Keystrokes, sneak, 0x13C);
ODERSO_OFFSET(Keystrokes, mouse, 0x13D);
ODERSO_OFFSET(Keystrokes, leftCPS, 0x13E);
ODERSO_OFFSET(Keystrokes, rightCPS, 0x13F);
ODERSO_OFFSET(Keystrokes, keyColors, 0x140);
#endif
