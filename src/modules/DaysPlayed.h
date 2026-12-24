#pragma once
#include "../sdk/Game.h"
#include "../core/HudModule.h"

// vtable 0x7b8a00, constructor 0x3f18a0
class DaysPlayed final : public HudModule {
public:
    Vec2 elementSize = {-1, -1};                  // 0xB0
    Vec2 lastPosition = {-1, -1};                 // 0xB8
    bool found{};                                 // 0xC0
    bool moved{};                                 // 0xC1
    std::byte _unkC2[6]{};
    sdk::UIControl* control{};                    // 0xC8
    bool wasMoving{};                             // 0xD0
    bool disable_{};                              // 0xD1
    bool noBackground{};                          // 0xD2
    bool move{};                                  // 0xD3
    Vec2 originalPosition = {-1, -1};             // 0xD4

    DaysPlayed();
    std::string getName() override;  // 1 0x3f2b80
    std::string getTranslationKey() override;  // 3 0x3f2cf0
    void onDisable() override;  // 12 0x1a42b0
    void onFrame() override;  // 13 0x3f2e80
    void vf16(void* ctx) override;  // 16 0x1a4430
    void renderInEditor(bool selected) override;  // 41 0x3f3ac0
    Vec2 getSize() override;  // 42 0x3f3e30
    HudModule::VanillaElement element();          
};
#if defined(_MSC_VER)
ODERSO_OFFSET(DaysPlayed, elementSize, 0xB0);
ODERSO_OFFSET(DaysPlayed, lastPosition, 0xB8);
ODERSO_OFFSET(DaysPlayed, found, 0xC0);
ODERSO_OFFSET(DaysPlayed, moved, 0xC1);
ODERSO_OFFSET(DaysPlayed, control, 0xC8);
ODERSO_OFFSET(DaysPlayed, wasMoving, 0xD0);
ODERSO_OFFSET(DaysPlayed, disable_, 0xD1);
ODERSO_OFFSET(DaysPlayed, noBackground, 0xD2);
ODERSO_OFFSET(DaysPlayed, move, 0xD3);
ODERSO_OFFSET(DaysPlayed, originalPosition, 0xD4);
#endif
