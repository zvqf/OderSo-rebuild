#pragma once
#include "../core/HudModule.h"

// vtable 0x7a63c0, constructor 0x175240
class Watermark final : public HudModule {
public:
    EnumSetting font{};                           // 0xB0
    float size{};                                 // 0xD0

    Watermark();
    std::string getName() override;  // 1 0x175a90
    std::string getTranslationKey() override;  // 3 0x175bf0
    void initPosition() override;  // 39 0x175d80
    void render() override;  // 40 0x175fe0
    Vec2 getSize() override;  // 42 0x1769f0
};
#if defined(_MSC_VER)
ODERSO_OFFSET(Watermark, font, 0xB0);
ODERSO_OFFSET(Watermark, size, 0xD0);
#endif
