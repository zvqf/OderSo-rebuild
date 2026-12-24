#pragma once
#include <regex>
#include "../core/HudModule.h"

// vtable 0x7ae0d0, constructor 0x27ac40
class Nick final : public Module {
public:
    std::string nickname = "Nicked";              // 0x80

    Nick();
    std::string getName() override;  // 1 0x27c040
    std::string getTranslationKey() override;  // 3 0x27c180
    void onEnable() override;  // 11 0x27c2f0
    void loadConfig(const Json& json) override;  // 18 0x27c7f0
    void saveConfig(Json& json) override;  // 19 0x27d5d0
};
#if defined(_MSC_VER)
ODERSO_OFFSET(Nick, nickname, 0x80);
#endif
