#pragma once
#include "../core/HudModule.h"

// vtable 0x7b7450, constructor 0x39b150
class CPSLimiter final : public Module {
public:
    bool limitLeft{};                             // 0x80
    bool limitRight{};                            // 0x81
    std::byte _unk82[2]{};
    int delayLeft{};                              // 0x84
    int delayRight{};                             // 0x88
    std::byte _unk8C[4]{};
    std::int64_t lastLeft{};                      // 0x90
    std::int64_t lastRight{};                     // 0x98

    CPSLimiter();
    std::string getName() override;  // 1 0x39c890
    std::string getTranslationKey() override;  // 3 0x39ca00
    void onEnable() override;  // 11 0x39cb90
};
#if defined(_MSC_VER)
ODERSO_OFFSET(CPSLimiter, limitLeft, 0x80);
ODERSO_OFFSET(CPSLimiter, limitRight, 0x81);
ODERSO_OFFSET(CPSLimiter, delayLeft, 0x84);
ODERSO_OFFSET(CPSLimiter, delayRight, 0x88);
ODERSO_OFFSET(CPSLimiter, lastLeft, 0x90);
ODERSO_OFFSET(CPSLimiter, lastRight, 0x98);
#endif
