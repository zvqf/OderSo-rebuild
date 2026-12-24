#pragma once
#include "../core/HudModule.h"

// vtable 0x7b2170, constructor 0x2c0310
class DebugMenu final : public Module {
public:
    bool deviceInformation{};                     // 0x80
    bool ignorePaperDoll{};                       // 0x81
    std::byte _unk82[6]{};
    EnumSetting blockLightFormat{};               // 0x88
    bool background{};                            // 0xA8
    std::byte _unkA9[3]{};
    Color backgroundColor{};                      // 0xAC
    std::byte _unkBC[4]{};
    EnumSetting font{};                           // 0xC0
    bool shadow{};                                // 0xE0
    bool rainbowText{};                           // 0xE1
    std::byte _unkE2[2]{};
    Color textColor{};                            // 0xE4
    std::byte _unkF4[4]{};
    bool version{};                               // 0xF8
    bool fps{};                                   // 0xF9
    bool world{};                                 // 0xFA
    bool server{};                                // 0xFB
    bool ping{};                                  // 0xFC
    bool player{};                                // 0xFD
    bool item{};                                  // 0xFE
    bool hardware{};                              // 0xFF
    bool hitTarget{};                             // 0x100
    bool worldInformation{};                      // 0x101
    bool crosshair{};                             // 0x102

    DebugMenu();
    std::string getName() override;  // 1 0x2c7a60
    std::string getTranslationKey() override;  // 3 0x2c7bc0
    bool isVisible() override;  // 21 0x63940
};
#if defined(_MSC_VER)
ODERSO_OFFSET(DebugMenu, deviceInformation, 0x80);
ODERSO_OFFSET(DebugMenu, ignorePaperDoll, 0x81);
ODERSO_OFFSET(DebugMenu, blockLightFormat, 0x88);
ODERSO_OFFSET(DebugMenu, background, 0xA8);
ODERSO_OFFSET(DebugMenu, backgroundColor, 0xAC);
ODERSO_OFFSET(DebugMenu, font, 0xC0);
ODERSO_OFFSET(DebugMenu, shadow, 0xE0);
ODERSO_OFFSET(DebugMenu, rainbowText, 0xE1);
ODERSO_OFFSET(DebugMenu, textColor, 0xE4);
ODERSO_OFFSET(DebugMenu, version, 0xF8);
ODERSO_OFFSET(DebugMenu, fps, 0xF9);
ODERSO_OFFSET(DebugMenu, world, 0xFA);
ODERSO_OFFSET(DebugMenu, server, 0xFB);
ODERSO_OFFSET(DebugMenu, ping, 0xFC);
ODERSO_OFFSET(DebugMenu, player, 0xFD);
ODERSO_OFFSET(DebugMenu, item, 0xFE);
ODERSO_OFFSET(DebugMenu, hardware, 0xFF);
ODERSO_OFFSET(DebugMenu, hitTarget, 0x100);
ODERSO_OFFSET(DebugMenu, worldInformation, 0x101);
ODERSO_OFFSET(DebugMenu, crosshair, 0x102);
#endif
