#pragma once
#include "../core/HudModule.h"

// vtable 0x7a9e70, constructor 0x21c690
class TimeChanger final : public Module {
public:
    int timePassageSpeed{};                       // 0x80
    bool realLifeTime{};                          // 0x84
    bool customTimePassageSpeed{};                // 0x85
    std::byte _unk86[2]{};
    int currentTime = -1;                         // 0x88
    int time{};                                   // 0x8C

    TimeChanger();
    std::string getName() override;  // 1 0x21df20
    std::string getTranslationKey() override;  // 3 0x21e080
    void onTick() override;  // 8 0x21e220
    void onEnable() override;  // 11 0x21e210
};
#if defined(_MSC_VER)
ODERSO_OFFSET(TimeChanger, timePassageSpeed, 0x80);
ODERSO_OFFSET(TimeChanger, realLifeTime, 0x84);
ODERSO_OFFSET(TimeChanger, customTimePassageSpeed, 0x85);
ODERSO_OFFSET(TimeChanger, currentTime, 0x88);
ODERSO_OFFSET(TimeChanger, time, 0x8C);
#endif
