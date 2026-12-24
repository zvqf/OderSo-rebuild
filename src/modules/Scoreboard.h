#pragma once
#include "../sdk/Game.h"
#include "../core/HudModule.h"

// vtable 0x7a8c30, constructor 0x1df430
class Scoreboard final : public HudModule {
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
    bool noNumbers{};                             // 0xD3
    bool move{};                                  // 0xD4
    std::byte _unkD5[3]{};
    Vec2 originalPosition = {-1, -1};             // 0xD8

    Scoreboard();
    std::string getName() override;  // 1 0x1e0ec0
    std::string getTranslationKey() override;  // 3 0x1e1030
    void onDisable() override;  // 12 0x1e11c0
    void onFrame() override;  // 13 0x1e1340
    void vf16(void* ctx) override;  // 16 0x1a4430
    void renderInEditor(bool selected) override;  // 41 0x1e21b0
    Vec2 getSize() override;  // 42 0x1e2530
    HudModule::VanillaElement element();          
};
#if defined(_MSC_VER)
ODERSO_OFFSET(Scoreboard, elementSize, 0xB0);
ODERSO_OFFSET(Scoreboard, lastPosition, 0xB8);
ODERSO_OFFSET(Scoreboard, found, 0xC0);
ODERSO_OFFSET(Scoreboard, moved, 0xC1);
ODERSO_OFFSET(Scoreboard, control, 0xC8);
ODERSO_OFFSET(Scoreboard, wasMoving, 0xD0);
ODERSO_OFFSET(Scoreboard, disable_, 0xD1);
ODERSO_OFFSET(Scoreboard, noBackground, 0xD2);
ODERSO_OFFSET(Scoreboard, noNumbers, 0xD3);
ODERSO_OFFSET(Scoreboard, move, 0xD4);
ODERSO_OFFSET(Scoreboard, originalPosition, 0xD8);
#endif
