#pragma once
#include "../core/HudModule.h"

// vtable 0x7b2be0, constructor 0x2e41e0
class GuiScaleChanger final : public Module {
public:
    float lastScale = -1.0f;                      // 0x80
    bool _unk84{};                                // 0x84
    std::byte _unk85[3]{};
    float scale{};                                // 0x88
    bool round{};                                 // 0x8C

    GuiScaleChanger();
    std::string getName() override;  // 1 0x2e4f60
    std::string getTranslationKey() override;  // 3 0x2e5100
    void onEnable() override;  // 11 0x2e5290
    void onDisable() override;  // 12 0x2e52b0
    void onFrame() override;  // 13 0x2e5370
};
#if defined(_MSC_VER)
ODERSO_OFFSET(GuiScaleChanger, lastScale, 0x80);
ODERSO_OFFSET(GuiScaleChanger, _unk84, 0x84);
ODERSO_OFFSET(GuiScaleChanger, scale, 0x88);
ODERSO_OFFSET(GuiScaleChanger, round, 0x8C);
#endif
