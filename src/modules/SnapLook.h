#pragma once
#include "../core/HudModule.h"

// vtable 0x7a9410, constructor 0x207480
class SnapLook final : public Module {
public:
    EnumSetting mode{};                           // 0x80

    SnapLook();
    std::string getName() override;  // 1 0x207f70
    std::string getTranslationKey() override;  // 3 0x2080c0
    bool isHold() override;  // 20 0x67ae0
};
#if defined(_MSC_VER)
ODERSO_OFFSET(SnapLook, mode, 0x80);
#endif
