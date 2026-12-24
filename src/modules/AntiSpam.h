#pragma once
#include <string>
#include <unordered_map>
#include "../core/HudModule.h"

// vtable 0x7bce10, constructor 0x4ae2b0
class AntiSpam final : public Module {
public:
    std::unordered_map<std::string, int> counts{}; // 0x80

    AntiSpam();
    std::string getName() override;  // 1 0x4ae530
    std::string getTranslationKey() override;  // 3 0x4ae680
    void onEnable() override;  // 11 0x4ae810
    void onDisable() override;  // 12 0x4aebb0
};
#if defined(_MSC_VER)
ODERSO_OFFSET(AntiSpam, counts, 0x80);
#endif
