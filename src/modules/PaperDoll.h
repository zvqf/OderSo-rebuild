#pragma once
#include "../sdk/Game.h"
#include "../core/HudModule.h"

// vtable 0x7aeb00, constructor 0x291b70
class PaperDoll final : public HudModule {
public:
    Vec2 elementSize = {-1, -1};                  // 0xB0
    Vec2 lastPosition = {-1, -1};                 // 0xB8
    float scale{};                                // 0xC0
    bool found{};                                 // 0xC4
    bool moved{};                                 // 0xC5
    std::byte _unkC6[2]{};
    sdk::UIControl* control{};                    // 0xC8
    bool wasMoving{};                             // 0xD0
    bool alwaysShow{};                            // 0xD1
    bool disable_{};                              // 0xD2
    bool move{};                                  // 0xD3
    Vec2 originalPosition = {-1, -1};             // 0xD4

    PaperDoll();
    std::string getName() override;  // 1 0x2933a0
    std::string getTranslationKey() override;  // 3 0x293500
    void onDisable() override;  // 12 0x293690
    void onFrame() override;  // 13 0x2937b0
    void vf16(void* ctx) override;  // 16 0x293790
    void renderInEditor(bool selected) override;  // 41 0x294290
    Vec2 getSize() override;  // 42 0x2945e0
    HudModule::VanillaElement element();          
};
#if defined(_MSC_VER)
ODERSO_OFFSET(PaperDoll, elementSize, 0xB0);
ODERSO_OFFSET(PaperDoll, lastPosition, 0xB8);
ODERSO_OFFSET(PaperDoll, scale, 0xC0);
ODERSO_OFFSET(PaperDoll, found, 0xC4);
ODERSO_OFFSET(PaperDoll, moved, 0xC5);
ODERSO_OFFSET(PaperDoll, control, 0xC8);
ODERSO_OFFSET(PaperDoll, wasMoving, 0xD0);
ODERSO_OFFSET(PaperDoll, alwaysShow, 0xD1);
ODERSO_OFFSET(PaperDoll, disable_, 0xD2);
ODERSO_OFFSET(PaperDoll, move, 0xD3);
ODERSO_OFFSET(PaperDoll, originalPosition, 0xD4);
#endif
