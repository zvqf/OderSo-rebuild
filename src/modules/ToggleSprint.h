#pragma once
#include "../core/HudModule.h"

// vtable 0x7aa120, constructor 0x220360
class ToggleSprint final : public TextHudModule {
public:
    bool alwaysSprint{};                          // 0x148
    bool hideText{};                              // 0x149
    bool toggled{};                               // 0x14A
    bool inEditor{};                              // 0x14B

    ToggleSprint();
    std::string getName() override;  // 1 0x2210b0
    std::string getTranslationKey() override;  // 3 0x221210
    void onTick() override;  // 8 0x2213a0
    void onKeyEvent(int k, bool down, bool* cancel) override;  // 10 0x2215b0
    void onDisable() override;  // 12 0x221510
    void onControllerButton(int button, bool down) override;  // 32 0x221670
    std::vector<std::string> getAliases() override;  // 38 0x2216d0
    void initPosition() override;  // 39 0x1ab630
    void render() override;  // 40 0x220300
    void renderInEditor(bool selected) override;  // 41 0x220320
    std::string getText() override;  // 45 0x2218f0
};
#if defined(_MSC_VER)
ODERSO_OFFSET(ToggleSprint, alwaysSprint, 0x148);
ODERSO_OFFSET(ToggleSprint, hideText, 0x149);
ODERSO_OFFSET(ToggleSprint, toggled, 0x14A);
ODERSO_OFFSET(ToggleSprint, inEditor, 0x14B);
#endif
