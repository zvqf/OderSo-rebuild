#pragma once
#include "../core/HudModule.h"

// vtable 0x7b1ec0, constructor 0x2b5f60
class EffectDisplay final : public HudModule {
public:
    EnumSetting font{};                           // 0xB0
    float size{};                                 // 0xD0
    std::byte _unkD4[4]{};
    EnumSetting textDisplayed{};                  // 0xD8
    Vec2 lastSize{};                              // 0xF8

    EffectDisplay();
    std::string getName() override;  // 1 0x2b7340
    std::string getTranslationKey() override;  // 3 0x2b74b0
    std::vector<std::string> getAliases() override;  // 38 0x2b7640
    void initPosition() override;  // 39 0x2b7850
    void render() override;  // 40 0x2b7a90
    void renderInEditor(bool selected) override;  // 41 0x2bae70
    Vec2 getSize() override;  // 42 0x2bb880
    bool shouldRender() override;  // 44 0x2bb800
    static void icon(float x, float y, float side, const std::string& texture, float alpha);
};
#if defined(_MSC_VER)
ODERSO_OFFSET(EffectDisplay, font, 0xB0);
ODERSO_OFFSET(EffectDisplay, size, 0xD0);
ODERSO_OFFSET(EffectDisplay, textDisplayed, 0xD8);
ODERSO_OFFSET(EffectDisplay, lastSize, 0xF8);
#endif
