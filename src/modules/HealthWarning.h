#pragma once
#include "../core/HudModule.h"

// vtable 0x7b2d20, constructor 0x2e5470
class HealthWarning final : public Module {
public:
    int health{};                                 // 0x80
    bool fadeColor{};                             // 0x84
    std::byte _unk85[3]{};
    Color color{};                                // 0x88
    bool showInUI{};                              // 0x98

    HealthWarning();
    std::string getName() override;  // 1 0x2e6e70
    std::string getTranslationKey() override;  // 3 0x2e6fe0
    void onFrame() override;  // 13 0x2e7170
};
#if defined(_MSC_VER)
ODERSO_OFFSET(HealthWarning, health, 0x80);
ODERSO_OFFSET(HealthWarning, fadeColor, 0x84);
ODERSO_OFFSET(HealthWarning, color, 0x88);
ODERSO_OFFSET(HealthWarning, showInUI, 0x98);
#endif
