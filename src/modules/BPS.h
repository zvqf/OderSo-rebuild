#pragma once
#include "../core/HudModule.h"

// vtable 0x7bd4b0, constructor 0x4c17a0
class BPS final : public TextHudModule {
public:

    BPS();
    std::string getName() override;  // 1 0x4c1a10
    std::string getTranslationKey() override;  // 3 0x4c1b50
    std::vector<std::string> getAliases() override;  // 38 0x4c1cb0
    void initPosition() override;  // 39 0x4c1ec0
    std::string getText() override;  // 45 0x4c1f00
};
#if defined(_MSC_VER)
#endif
