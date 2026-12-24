#pragma once
#include "../sdk/Game.h"
#include "../core/HudModule.h"

// vtable 0x7a8820, constructor 0x1ae910
class RenderDistance final : public Module {
public:
    sdk::IntOption* viewDistance{};               // 0x80
    sdk::IntOption* rayTracedViewDistance{};      // 0x88
    sdk::IntOption* deferredViewDistance{};       // 0x90
    int lastDistance{};                           // 0x98
    int changeAmount{};                           // 0x9C
    int increaseKey{};                            // 0xA0
    int decreaseKey{};                            // 0xA4
    bool displayMessage{};                        // 0xA8

    RenderDistance();
    std::string getName() override;  // 1 0x1b1130
    void onTick() override;  // 8 0x1b1300
    void onKeyEvent(int k, bool down, bool* cancel) override;  // 10 0x1b13c0
    void onEnable() override;  // 11 0x1b12a0
    void onMouseEvent(int button, bool down, bool* cancel) override;  // 31 0x1b2070
    void onControllerEvent(int button, bool down, bool* cancel) override;  // 33 0x1b2110
    sdk::IntOption* current() const;              
    void press(int k, bool down, bool* cancel);   
    void change(int delta);                       // 0x1b1410 and 0x1b1a40
};
#if defined(_MSC_VER)
ODERSO_OFFSET(RenderDistance, viewDistance, 0x80);
ODERSO_OFFSET(RenderDistance, rayTracedViewDistance, 0x88);
ODERSO_OFFSET(RenderDistance, deferredViewDistance, 0x90);
ODERSO_OFFSET(RenderDistance, lastDistance, 0x98);
ODERSO_OFFSET(RenderDistance, changeAmount, 0x9C);
ODERSO_OFFSET(RenderDistance, increaseKey, 0xA0);
ODERSO_OFFSET(RenderDistance, decreaseKey, 0xA4);
ODERSO_OFFSET(RenderDistance, displayMessage, 0xA8);
#endif
