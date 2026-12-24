#pragma once
#include "../core/HudModule.h"

// vtable 0x7a6670, constructor 0x188200
class WeatherChanger final : public Module {
public:
    EnumSetting weather{};                        // 0x80
    float intensity{};                            // 0xA0

    WeatherChanger();
    std::string getName() override;  // 1 0x1894d0
    std::string getTranslationKey() override;  // 3 0x189640
};
#if defined(_MSC_VER)
ODERSO_OFFSET(WeatherChanger, weather, 0x80);
ODERSO_OFFSET(WeatherChanger, intensity, 0xA0);
#endif
