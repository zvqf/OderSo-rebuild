#pragma once
#include "../core/HudModule.h"

// vtable 0x7b26e0, constructor 0x2df740
class FogColor final : public Module {
public:
    bool rainbow{};                               // 0x80
    std::byte _unk81[3]{};
    Color color{};                                // 0x84

    FogColor();
    std::string getName() override;  // 1 0x2e0370
    std::string getTranslationKey() override;  // 3 0x2e04c0
};
#if defined(_MSC_VER)
ODERSO_OFFSET(FogColor, rainbow, 0x80);
ODERSO_OFFSET(FogColor, color, 0x84);
#endif
