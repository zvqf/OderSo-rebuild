#pragma once
#include "../core/HudModule.h"

// vtable 0x7b38c0, constructor 0x378510
class Level final : public TextHudModule {
public:

    Level();
    std::string getName() override;  // 1 0x378d10
    std::string getTranslationKey() override;  // 3 0x378e60
    void initPosition() override;  // 39 0x378fd0
    std::string getText() override;  // 45 0x379010
};
#if defined(_MSC_VER)
#endif
