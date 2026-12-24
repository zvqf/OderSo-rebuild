#pragma once
#include "../core/HudModule.h"

// vtable 0x7b2aa0, constructor 0x2e28d0
class GlintColor final : public Module {
public:
    bool rainbow{};                               // 0x80
    std::byte _unk81[3]{};
    Color color{};                                // 0x84
    float opacity{};                              // 0x94
    Color applied{};                              // 0x98

    GlintColor();
    std::string getName() override;  // 1 0x2e3cd0
    std::string getTranslationKey() override;  // 3 0x2e3e40
    void onFrame() override;  // 13 0x2e3fd0
};
#if defined(_MSC_VER)
ODERSO_OFFSET(GlintColor, rainbow, 0x80);
ODERSO_OFFSET(GlintColor, color, 0x84);
ODERSO_OFFSET(GlintColor, opacity, 0x94);
ODERSO_OFFSET(GlintColor, applied, 0x98);
#endif
