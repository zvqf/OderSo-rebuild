#pragma once
#include "../core/HudModule.h"

// vtable 0x7a6230, constructor 0x16dcf0
class Waila final : public HudModule {
public:
    EnumSetting font{};                           // 0xB0
    float size{};                                 // 0xD0
    bool simpleNames{};                           // 0xD4
    bool showNametag{};                           // 0xD5
    std::byte _unkD6[2]{};
    Color textColor{};                            // 0xD8
    Color backgroundColor{};                      // 0xE8
    Vec2 lastSize{};                              // 0xF8

    Waila();
    std::string getName() override;  // 1 0x16fc50
    std::string getTranslationKey() override;  // 3 0x16fda0
    void initPosition() override;  // 39 0x16ff10
    void render() override;  // 40 0x16ffe0
    void renderInEditor(bool selected) override;  // 41 0x174bf0
    Vec2 getSize() override;  // 42 0x175230
    int fontId() const;                           
    std::string targetText() const;               
};
#if defined(_MSC_VER)
ODERSO_OFFSET(Waila, font, 0xB0);
ODERSO_OFFSET(Waila, size, 0xD0);
ODERSO_OFFSET(Waila, simpleNames, 0xD4);
ODERSO_OFFSET(Waila, showNametag, 0xD5);
ODERSO_OFFSET(Waila, textColor, 0xD8);
ODERSO_OFFSET(Waila, backgroundColor, 0xE8);
ODERSO_OFFSET(Waila, lastSize, 0xF8);
#endif
