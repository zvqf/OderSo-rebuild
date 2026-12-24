#pragma once
#include <unordered_map>
#include "../core/HudModule.h"

// vtable 0x7a9bc0, constructor 0x218f10
class TextHotkey final : public Module {
public:
    std::unordered_map<int, std::string> hotkeys{}; // 0x80

    TextHotkey();
    std::string getName() override;  // 1 0x2192d0
    std::string getTranslationKey() override;  // 3 0x219440
    void onKeyEvent(int k, bool down, bool* cancel) override;  // 10 0x219d40
    void loadConfig(const Json& json) override;  // 18 0x219f40
    void saveConfig(Json& json) override;  // 19 0x21af60
    void onMouseEvent(int button, bool down, bool* cancel) override;  // 31 0x219e30
};
#if defined(_MSC_VER)
ODERSO_OFFSET(TextHotkey, hotkeys, 0x80);
#endif
