#pragma once
#include "../core/HudModule.h"

// vtable 0x7a9550, constructor 0x208250
class StickSensitivity final : public Module {
public:
    float deadZoneLSX{};                          // 0x80
    float deadZoneLSY{};                          // 0x84
    float deadZoneRSX{};                          // 0x88
    float deadZoneRSY{};                          // 0x8C
    float multiplierLSX{};                        // 0x90
    float multiplierLSY{};                        // 0x94
    float multiplierRSY{};                        // 0x98
    float multiplierRSX{};                        // 0x9C

    StickSensitivity();
    std::string getName() override;  // 1 0x20b740
    std::string getTranslationKey() override;  // 3 0x20b8e0
};
#if defined(_MSC_VER)
ODERSO_OFFSET(StickSensitivity, deadZoneLSX, 0x80);
ODERSO_OFFSET(StickSensitivity, deadZoneLSY, 0x84);
ODERSO_OFFSET(StickSensitivity, deadZoneRSX, 0x88);
ODERSO_OFFSET(StickSensitivity, deadZoneRSY, 0x8C);
ODERSO_OFFSET(StickSensitivity, multiplierLSX, 0x90);
ODERSO_OFFSET(StickSensitivity, multiplierLSY, 0x94);
ODERSO_OFFSET(StickSensitivity, multiplierRSY, 0x98);
ODERSO_OFFSET(StickSensitivity, multiplierRSX, 0x9C);
#endif
