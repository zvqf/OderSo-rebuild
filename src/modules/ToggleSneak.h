#pragma once
#include "../core/HudModule.h"

// vtable 0x7a9fb0, constructor 0x21e380
class ToggleSneak final : public TextHudModule {
public:
    bool alwaysSneak{};                           // 0x148
    bool hideText{};                              // 0x149
    bool toggled{};                               // 0x14A
    bool inEditor{};                              // 0x14B

    ToggleSneak();
    std::string getName() override;  // 1 0x21f090
    std::string getTranslationKey() override;  // 3 0x21f1f0
    void onTick() override;  // 8 0x21f380
    void onKeyEvent(int k, bool down, bool* cancel) override;  // 10 0x21f6e0
    void onDisable() override;  // 12 0x21f640
    void onControllerButton(int button, bool down) override;  // 32 0x21f7a0
    std::vector<std::string> getAliases() override;  // 38 0x21f820
    void initPosition() override;  // 39 0x21fa30
    void render() override;  // 40 0x220300
    void renderInEditor(bool selected) override;  // 41 0x220320
    std::string getText() override;  // 45 0x21fa70
};
#if defined(_MSC_VER)
ODERSO_OFFSET(ToggleSneak, alwaysSneak, 0x148);
ODERSO_OFFSET(ToggleSneak, hideText, 0x149);
ODERSO_OFFSET(ToggleSneak, toggled, 0x14A);
ODERSO_OFFSET(ToggleSneak, inEditor, 0x14B);
#endif
