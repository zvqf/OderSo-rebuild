#pragma once
#include "../core/HudModule.h"

// vtable 0x7b8890, constructor 0x3ed320
class DayTime final : public TextHudModule {
public:
    EnumSetting daytimeFormat{};                  // 0x148

    DayTime();
    std::string getName() override;  // 1 0x3eec40
    std::string getTranslationKey() override;  // 3 0x3eed90
    void initPosition() override;  // 39 0x3eef20
    std::string getText() override;  // 45 0x3eef60
};
#if defined(_MSC_VER)
ODERSO_OFFSET(DayTime, daytimeFormat, 0x148);
#endif
