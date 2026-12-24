#pragma once
#include <array>
#include "../core/HudModule.h"

// vtable 0x7b8190, constructor 0x3cf680
class ConDisplay final : public HudModule {
public:
    EnumSetting font{};                           // 0xB0
    bool shadow{};                                // 0xD0
    bool rainbowText{};                           // 0xD1
    std::byte _unkD2[2]{};
    Color textColor{};                            // 0xD4
    Color rainbowColor = {1, 1, 1, 1};            // 0xE4
    float size{};                                 // 0xF4
    float smoothness{};                           // 0xF8
    float radius{};                               // 0xFC
    bool animation{};                             // 0x100
    std::byte _unk101[3]{};
    float animationSpeed{};                       // 0x104
    EnumSetting buttonLayout{};                   // 0x108
    Color background{};                           // 0x128
    Color pressed{};                              // 0x138
    Color stickUnpressed{};                       // 0x148
    Color stickPressed{};                         // 0x158
    std::array<Color, 14> colors{};               // 0x168

    ConDisplay();
    std::string getName() override;  // 1 0x3d4d70
    std::string getTranslationKey() override;  // 3 0x3d4ee0
    void onEnable() override;  // 11 0x3d5070
    std::vector<std::string> getAliases() override;  // 38 0x3d50f0
    void initPosition() override;  // 39 0x3d8350
    void render() override;  // 40 0x3d8590
    Vec2 getSize() override;  // 42 0x3d8bb0
    int fontId() const;                           
    Color labelColor() const;                     
    void drawShoulder(int i, Vec2 at);            // 0x3d79c0 (triggers), 0x3d7040 (buttons)
    void drawStick(int i, Vec2 at);               // 0x3d54f0
    void drawFace(int button, Vec2 at);           // 0x3d5f30
    void drawPad(Vec2 at);                        // 0x3d6bb0
};
#if defined(_MSC_VER)
ODERSO_OFFSET(ConDisplay, font, 0xB0);
ODERSO_OFFSET(ConDisplay, shadow, 0xD0);
ODERSO_OFFSET(ConDisplay, rainbowText, 0xD1);
ODERSO_OFFSET(ConDisplay, textColor, 0xD4);
ODERSO_OFFSET(ConDisplay, rainbowColor, 0xE4);
ODERSO_OFFSET(ConDisplay, size, 0xF4);
ODERSO_OFFSET(ConDisplay, smoothness, 0xF8);
ODERSO_OFFSET(ConDisplay, radius, 0xFC);
ODERSO_OFFSET(ConDisplay, animation, 0x100);
ODERSO_OFFSET(ConDisplay, animationSpeed, 0x104);
ODERSO_OFFSET(ConDisplay, buttonLayout, 0x108);
ODERSO_OFFSET(ConDisplay, background, 0x128);
ODERSO_OFFSET(ConDisplay, pressed, 0x138);
ODERSO_OFFSET(ConDisplay, stickUnpressed, 0x148);
ODERSO_OFFSET(ConDisplay, stickPressed, 0x158);
ODERSO_OFFSET(ConDisplay, colors, 0x168);
#endif
