#pragma once
#include "../core/HudModule.h"

// vtable 0x7b8610, constructor 0x3e77b0
class CustomHitSound final : public Module {
public:
    float volume{};                               // 0x80
    std::byte _unk84[4]{};
    std::string sound = "hit.wav";                // 0x88

    CustomHitSound();
    std::string getName() override;  // 1 0x3e8140
    std::string getTranslationKey() override;  // 3 0x3e82b0
    void onEnable() override;  // 11 0x3e9f20
    void onDisable() override;  // 12 0x3eb440
    void loadConfig(const Json& json) override;  // 18 0x3eb580
    void saveConfig(Json& json) override;  // 19 0x3ebdd0
    void onAttack(void* target) override;  // 34 0x3ec680
};
#if defined(_MSC_VER)
ODERSO_OFFSET(CustomHitSound, volume, 0x80);
ODERSO_OFFSET(CustomHitSound, sound, 0x88);
#endif
