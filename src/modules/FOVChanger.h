#pragma once
#include <array>
#include "../core/HudModule.h"

// vtable 0x7b22f0, constructor 0x2dce50
class FOVChanger final : public Module {
public:
    float savedFov = 60.0f;                       // 0x80
    float fov{};                                  // 0x84

    FOVChanger();
    std::string getName() override;  // 1 0x2dd5e0
    std::string getTranslationKey() override;  // 3 0x2dd750
    void onTick() override;  // 8 0x2ddd50
    void onEnable() override;  // 11 0x2dd8e0
    void onDisable() override;  // 12 0x2ddb90
    static std::array<std::uint8_t, 11>& saved(); // 0x976fdc and 0x976fe4
};
#if defined(_MSC_VER)
ODERSO_OFFSET(FOVChanger, savedFov, 0x80);
ODERSO_OFFSET(FOVChanger, fov, 0x84);
#endif
