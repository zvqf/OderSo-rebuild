#pragma once
#include "../sdk/Game.h"
#include "../core/HudModule.h"

// vtable 0x7b7590, constructor 0x39cc60
class Chat final : public HudModule {
public:
    Vec2 elementSize = {-1, -1};                  // 0xB0
    Vec2 lastPosition = {-1, -1};                 // 0xB8
    bool found{};                                 // 0xC0
    bool moved{};                                 // 0xC1
    std::byte _unkC2[6]{};
    sdk::UIControl* control{};                    // 0xC8
    bool wasMoving{};                             // 0xD0
    std::byte _unkD1[3]{};
    float _unkD4 = -1.0f;                         // 0xD4
    float _unkD8 = -1.0f;                         // 0xD8
    float _unkDC = -1.0f;                         // 0xDC
    float _unkE0 = -1.0f;                         // 0xE0
    float lastScale = 1.0f;                       // 0xE4
    int relayoutIn{};                             // 0xE8
    bool headsShown{};                            // 0xEC
    bool chatHeads{};                             // 0xED
    bool isometricHeads{};                        // 0xEE
    bool disable_{};                              // 0xEF
    bool noBackground{};                          // 0xF0
    bool move{};                                  // 0xF1
    std::byte _unkF2[2]{};
    float scale{};                                // 0xF4
    int maxWidth{};                               // 0xF8
    int maxHeight{};                              // 0xFC
    Vec2 originalPosition = {-1, -1};             // 0x100

    Chat();
    std::string getName() override;  // 1 0x39fba0
    std::string getTranslationKey() override;  // 3 0x39fce0
    void onDisable() override;  // 12 0x39fe50
    void onFrame() override;  // 13 0x3a05c0
    void vf16(void* ctx) override;  // 16 0x1a4430
    void renderInEditor(bool selected) override;  // 41 0x3a1550
    Vec2 getSize() override;  // 42 0x3a18f0
    HudModule::VanillaElement element();          
};
#if defined(_MSC_VER)
ODERSO_OFFSET(Chat, elementSize, 0xB0);
ODERSO_OFFSET(Chat, lastPosition, 0xB8);
ODERSO_OFFSET(Chat, found, 0xC0);
ODERSO_OFFSET(Chat, moved, 0xC1);
ODERSO_OFFSET(Chat, control, 0xC8);
ODERSO_OFFSET(Chat, wasMoving, 0xD0);
ODERSO_OFFSET(Chat, _unkD4, 0xD4);
ODERSO_OFFSET(Chat, _unkD8, 0xD8);
ODERSO_OFFSET(Chat, _unkDC, 0xDC);
ODERSO_OFFSET(Chat, _unkE0, 0xE0);
ODERSO_OFFSET(Chat, lastScale, 0xE4);
ODERSO_OFFSET(Chat, relayoutIn, 0xE8);
ODERSO_OFFSET(Chat, headsShown, 0xEC);
ODERSO_OFFSET(Chat, chatHeads, 0xED);
ODERSO_OFFSET(Chat, isometricHeads, 0xEE);
ODERSO_OFFSET(Chat, disable_, 0xEF);
ODERSO_OFFSET(Chat, noBackground, 0xF0);
ODERSO_OFFSET(Chat, move, 0xF1);
ODERSO_OFFSET(Chat, scale, 0xF4);
ODERSO_OFFSET(Chat, maxWidth, 0xF8);
ODERSO_OFFSET(Chat, maxHeight, 0xFC);
ODERSO_OFFSET(Chat, originalPosition, 0x100);
#endif
