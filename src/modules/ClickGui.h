#pragma once
#include "../core/HudModule.h"

// vtable 0x7b7980, constructor 0x3a65e0
class ClickGui final : public Module {
public:
    bool backgroundWarned{};                      // 0x80
    bool opening{};                               // 0x81
    bool showTooltips{};                          // 0x82
    bool customBackground{};                      // 0x83
    bool useGIF{};                                // 0x84
    std::byte _unk85[3]{};
    float backgroundOpacity{};                    // 0x88
    std::byte _unk8C[36]{};
    std::byte _unkB0[32]{};
    std::byte _unkD0[56]{};
    float progress0{};                            // 0x108
    float progress1{};                            // 0x10C
    float progress2{};                            // 0x110
    std::byte _unk114[4]{};
    EnumSetting category_{};                      // 0x118
    float guiWidth{};                             // 0x138
    float guiHeight{};                            // 0x13C
    float moduleSectTop{};                        // 0x140
    float moduleSectLeft{};                       // 0x144
    Color accentColor{};                          // 0x148
    Color accentOutlineColor{};                   // 0x158
    float accentHoverOpacity{};                   // 0x168
    float roundingRadius{};                       // 0x16C
    float roundingSmoothness{};                   // 0x170
    float roundingOutlineSize{};                  // 0x174
    Color bgColor{};                              // 0x178
    Color bgOutlineColor{};                       // 0x188
    Color lightBackdropColor{};                   // 0x198
    Color darkBackdropColor{};                    // 0x1A8
    bool enabledModulesOnTop{};                   // 0x1B8
    bool keepSearchText{};                        // 0x1B9
    bool overrideAccent{};                        // 0x1BA
    std::byte _unk1BB[1]{};
    Color moduleColor{};                          // 0x1BC
    Color moduleOutlineColor{};                   // 0x1CC
    float moduleHoverOpacity{};                   // 0x1DC
    int modulesPerRow{};                          // 0x1E0
    int modulesPerCol{};                          // 0x1E4
    float padding{};                              // 0x1E8
    float cornerRadius{};                         // 0x1EC
    bool overrideAccent2{};                       // 0x1F0
    std::byte _unk1F1[3]{};
    Color configColor{};                          // 0x1F4
    Color configOutlineColor{};                   // 0x204
    float configHoverOpacity{};                   // 0x214
    int configsPerRow{};                          // 0x218
    int configsPerCol{};                          // 0x21C
    float padding2{};                             // 0x220
    float cornerRoundness{};                      // 0x224
    bool overrideAccent3{};                       // 0x228
    std::byte _unk229[3]{};
    Color settingsBGColor{};                      // 0x22C
    Color settingsBGOutlineColor{};               // 0x23C
    float cornerRounding{};                       // 0x24C
    bool overrideAccent4{};                       // 0x250
    std::byte _unk251[3]{};
    Color buttonColor{};                          // 0x254
    Color buttonOutlineColor{};                   // 0x264
    float buttonHoverOpacity{};                   // 0x274
    Color enabledButtonCol{};                     // 0x278
    Color disabledButtonCol{};                    // 0x288
    Color blockedButtonCol{};                     // 0x298
    float hoverBrightness{};                      // 0x2A8
    float roundnessRadius{};                      // 0x2AC
    bool disableOnMove{};                         // 0x2B0
    bool disableOnDamage{};                       // 0x2B1
    bool displayNew{};                            // 0x2B2
    bool openAnimation{};                         // 0x2B3
    int moduleMoveSpeed{};                        // 0x2B4

    ClickGui();
    std::string getName() override;  // 1 0x3bc060
    std::string getTranslationKey() override;  // 3 0x3bc1b0
    void onTick() override;  // 8 0x3bd710
    void onEnable() override;  // 11 0x3bc340
    void onDisable() override;  // 12 0x3bd4c0
    void loadConfig(const Json& json) override;  // 18 0x3bdc70
};
#if defined(_MSC_VER)
ODERSO_OFFSET(ClickGui, backgroundWarned, 0x80);
ODERSO_OFFSET(ClickGui, opening, 0x81);
ODERSO_OFFSET(ClickGui, showTooltips, 0x82);
ODERSO_OFFSET(ClickGui, customBackground, 0x83);
ODERSO_OFFSET(ClickGui, useGIF, 0x84);
ODERSO_OFFSET(ClickGui, backgroundOpacity, 0x88);
ODERSO_OFFSET(ClickGui, progress0, 0x108);
ODERSO_OFFSET(ClickGui, progress1, 0x10C);
ODERSO_OFFSET(ClickGui, progress2, 0x110);
ODERSO_OFFSET(ClickGui, category_, 0x118);
ODERSO_OFFSET(ClickGui, guiWidth, 0x138);
ODERSO_OFFSET(ClickGui, guiHeight, 0x13C);
ODERSO_OFFSET(ClickGui, moduleSectTop, 0x140);
ODERSO_OFFSET(ClickGui, moduleSectLeft, 0x144);
ODERSO_OFFSET(ClickGui, accentColor, 0x148);
ODERSO_OFFSET(ClickGui, accentOutlineColor, 0x158);
ODERSO_OFFSET(ClickGui, accentHoverOpacity, 0x168);
ODERSO_OFFSET(ClickGui, roundingRadius, 0x16C);
ODERSO_OFFSET(ClickGui, roundingSmoothness, 0x170);
ODERSO_OFFSET(ClickGui, roundingOutlineSize, 0x174);
ODERSO_OFFSET(ClickGui, bgColor, 0x178);
ODERSO_OFFSET(ClickGui, bgOutlineColor, 0x188);
ODERSO_OFFSET(ClickGui, lightBackdropColor, 0x198);
ODERSO_OFFSET(ClickGui, darkBackdropColor, 0x1A8);
ODERSO_OFFSET(ClickGui, enabledModulesOnTop, 0x1B8);
ODERSO_OFFSET(ClickGui, keepSearchText, 0x1B9);
ODERSO_OFFSET(ClickGui, overrideAccent, 0x1BA);
ODERSO_OFFSET(ClickGui, moduleColor, 0x1BC);
ODERSO_OFFSET(ClickGui, moduleOutlineColor, 0x1CC);
ODERSO_OFFSET(ClickGui, moduleHoverOpacity, 0x1DC);
ODERSO_OFFSET(ClickGui, modulesPerRow, 0x1E0);
ODERSO_OFFSET(ClickGui, modulesPerCol, 0x1E4);
ODERSO_OFFSET(ClickGui, padding, 0x1E8);
ODERSO_OFFSET(ClickGui, cornerRadius, 0x1EC);
ODERSO_OFFSET(ClickGui, overrideAccent2, 0x1F0);
ODERSO_OFFSET(ClickGui, configColor, 0x1F4);
ODERSO_OFFSET(ClickGui, configOutlineColor, 0x204);
ODERSO_OFFSET(ClickGui, configHoverOpacity, 0x214);
ODERSO_OFFSET(ClickGui, configsPerRow, 0x218);
ODERSO_OFFSET(ClickGui, configsPerCol, 0x21C);
ODERSO_OFFSET(ClickGui, padding2, 0x220);
ODERSO_OFFSET(ClickGui, cornerRoundness, 0x224);
ODERSO_OFFSET(ClickGui, overrideAccent3, 0x228);
ODERSO_OFFSET(ClickGui, settingsBGColor, 0x22C);
ODERSO_OFFSET(ClickGui, settingsBGOutlineColor, 0x23C);
ODERSO_OFFSET(ClickGui, cornerRounding, 0x24C);
ODERSO_OFFSET(ClickGui, overrideAccent4, 0x250);
ODERSO_OFFSET(ClickGui, buttonColor, 0x254);
ODERSO_OFFSET(ClickGui, buttonOutlineColor, 0x264);
ODERSO_OFFSET(ClickGui, buttonHoverOpacity, 0x274);
ODERSO_OFFSET(ClickGui, enabledButtonCol, 0x278);
ODERSO_OFFSET(ClickGui, disabledButtonCol, 0x288);
ODERSO_OFFSET(ClickGui, blockedButtonCol, 0x298);
ODERSO_OFFSET(ClickGui, hoverBrightness, 0x2A8);
ODERSO_OFFSET(ClickGui, roundnessRadius, 0x2AC);
ODERSO_OFFSET(ClickGui, disableOnMove, 0x2B0);
ODERSO_OFFSET(ClickGui, disableOnDamage, 0x2B1);
ODERSO_OFFSET(ClickGui, displayNew, 0x2B2);
ODERSO_OFFSET(ClickGui, openAnimation, 0x2B3);
ODERSO_OFFSET(ClickGui, moduleMoveSpeed, 0x2B4);
#endif
