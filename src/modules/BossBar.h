#pragma once
#include "../sdk/Game.h"
#include "../core/HudModule.h"

// vtable 0x7b6fe0, constructor 0x38add0
class BossBar final : public HudModule {
public:
    Vec2 elementSize = {-1, -1};                  // 0xB0
    Vec2 lastPosition = {-1, -1};                 // 0xB8
    bool found{};                                 // 0xC0
    bool moved{};                                 // 0xC1
    std::byte _unkC2[6]{};
    sdk::UIControl* control{};                    // 0xC8
    bool wasMoving{};                             // 0xD0
    bool disable_{};                              // 0xD1
    bool move{};                                  // 0xD2
    std::byte _unkD3[1]{};
    Vec2 originalPosition = {-1, -1};             // 0xD4

    BossBar();
    std::string getName() override;  // 1 0x38ba70
    std::string getTranslationKey() override;  // 3 0x38bbc0
    void onDisable() override;  // 12 0x1a42b0
    void onFrame() override;  // 13 0x38bd50
    void vf16(void* ctx) override;  // 16 0x1a4430
    void renderInEditor(bool selected) override;  // 41 0x38c9b0
    Vec2 getSize() override;  // 42 0x38ccf0
    HudModule::VanillaElement element();          
};
#if defined(_MSC_VER)
ODERSO_OFFSET(BossBar, elementSize, 0xB0);
ODERSO_OFFSET(BossBar, lastPosition, 0xB8);
ODERSO_OFFSET(BossBar, found, 0xC0);
ODERSO_OFFSET(BossBar, moved, 0xC1);
ODERSO_OFFSET(BossBar, control, 0xC8);
ODERSO_OFFSET(BossBar, wasMoving, 0xD0);
ODERSO_OFFSET(BossBar, disable_, 0xD1);
ODERSO_OFFSET(BossBar, move, 0xD2);
ODERSO_OFFSET(BossBar, originalPosition, 0xD4);
#endif
