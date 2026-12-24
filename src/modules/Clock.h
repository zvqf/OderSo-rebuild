#pragma once
#include "../core/HudModule.h"

// vtable 0x7b7ac0, constructor 0x3bdca0
class Clock final : public TextHudModule {
public:
    EnumSetting timeFormat{};                     // 0x148
    EnumSetting timeSeparator{};                  // 0x168
    bool seconds{};                               // 0x188
    bool date{};                                  // 0x189
    bool fullYear{};                              // 0x18A
    std::byte _unk18B[5]{};
    EnumSetting dateFormat{};                     // 0x190
    EnumSetting dateSeparator{};                  // 0x1B0

    Clock();
    std::string getName() override;  // 1 0x3c1740
    std::string getTranslationKey() override;  // 3 0x3c1890
    void initPosition() override;  // 39 0x3c1a00
    std::string getText() override;  // 45 0x3c1a40
};
#if defined(_MSC_VER)
ODERSO_OFFSET(Clock, timeFormat, 0x148);
ODERSO_OFFSET(Clock, timeSeparator, 0x168);
ODERSO_OFFSET(Clock, seconds, 0x188);
ODERSO_OFFSET(Clock, date, 0x189);
ODERSO_OFFSET(Clock, fullYear, 0x18A);
ODERSO_OFFSET(Clock, dateFormat, 0x190);
ODERSO_OFFSET(Clock, dateSeparator, 0x1B0);
#endif
