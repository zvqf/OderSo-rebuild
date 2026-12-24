#pragma once
#include "../sdk/Game.h"
#include "../core/HudModule.h"

// vtable 0x7a83d0, constructor 0x1a1360
class Position final : public HudModule {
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

    Position();
    std::string getName() override;  // 1 0x1a3fd0
    std::string getTranslationKey() override;  // 3 0x1a4120
    void onDisable() override;  // 12 0x1a42b0
    void onFrame() override;  // 13 0x1a4450
    void vf16(void* ctx) override;  // 16 0x1a4430
    void renderInEditor(bool selected) override;  // 41 0x1a5100
    Vec2 getSize() override;  // 42 0x1a56f0
    HudModule::VanillaElement element();          
};
#if defined(_MSC_VER)
ODERSO_OFFSET(Position, elementSize, 0xB0);
ODERSO_OFFSET(Position, lastPosition, 0xB8);
ODERSO_OFFSET(Position, found, 0xC0);
ODERSO_OFFSET(Position, moved, 0xC1);
ODERSO_OFFSET(Position, control, 0xC8);
ODERSO_OFFSET(Position, wasMoving, 0xD0);
ODERSO_OFFSET(Position, disable_, 0xD1);
ODERSO_OFFSET(Position, noBackground, 0xD2);
ODERSO_OFFSET(Position, move, 0xD3);
ODERSO_OFFSET(Position, originalPosition, 0xD4);
#endif
