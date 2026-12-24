#pragma once
#include "../core/HudModule.h"

// vtable 0x7ae850, constructor 0x289a00
class NullMovement final : public Module {
public:
    bool ignoreSecond{};                          // 0x80
    bool forwardBackward{};                       // 0x81
    bool leftRight{};                             // 0x82

    NullMovement();
    std::string getName() override;  // 1 0x28ae80
    std::string getTranslationKey() override;  // 3 0x28afe0
};
#if defined(_MSC_VER)
ODERSO_OFFSET(NullMovement, ignoreSecond, 0x80);
ODERSO_OFFSET(NullMovement, forwardBackward, 0x81);
ODERSO_OFFSET(NullMovement, leftRight, 0x82);
#endif
