#pragma once
#include "../core/HudModule.h"

// vtable 0x7a9690, constructor 0x20ba70
class Stopwatch final : public TextHudModule {
public:
    bool stopOnEvent{};                           // 0x148
    bool stopOnEnderDragon{};                     // 0x149
    bool stopOnWither{};                          // 0x14A
    bool showMilliseconds{};                      // 0x14B
    int startStopKey{};                           // 0x14C
    int resetKey{};                               // 0x150
    bool running{};                               // 0x154
    std::byte _unk155[3]{};
    std::int64_t startedAt{};                     // 0x158
    std::int64_t elapsed{};                       // 0x160

    Stopwatch();
    std::string getName() override;  // 1 0x20f3b0
    std::string getTranslationKey() override;  // 3 0x20f510
    void onTick() override;  // 8 0x20f7e0
    void onKeyEvent(int k, bool down, bool* cancel) override;  // 10 0x20f6a0
    void onFrame() override;  // 13 0x20f730
    void onMouseEvent(int button, bool down, bool* cancel) override;  // 31 0x20f880
    void onControllerEvent(int button, bool down, bool* cancel) override;  // 33 0x20f950
    void resetSettings() override;  // 37 0x20f9e0
    void initPosition() override;  // 39 0x20fa20
    std::string getText() override;  // 45 0x20fc80
    void start();                                 // button "Start"
    void stop();                                  // button "Stop"
    void reset();                                 // button "Reset"
    void press(int k, bool down, bool* cancel);   // shared by the three input methods
};
#if defined(_MSC_VER)
ODERSO_OFFSET(Stopwatch, stopOnEvent, 0x148);
ODERSO_OFFSET(Stopwatch, stopOnEnderDragon, 0x149);
ODERSO_OFFSET(Stopwatch, stopOnWither, 0x14A);
ODERSO_OFFSET(Stopwatch, showMilliseconds, 0x14B);
ODERSO_OFFSET(Stopwatch, startStopKey, 0x14C);
ODERSO_OFFSET(Stopwatch, resetKey, 0x150);
ODERSO_OFFSET(Stopwatch, running, 0x154);
ODERSO_OFFSET(Stopwatch, startedAt, 0x158);
ODERSO_OFFSET(Stopwatch, elapsed, 0x160);
#endif
