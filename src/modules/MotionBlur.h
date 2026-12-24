#pragma once
#include <deque>
#include "../core/HudModule.h"

// vtable 0x7ade50, constructor 0x272a10
class MotionBlur final : public Module {
public:
    struct Sample { std::int64_t time = 0; Vec2 rotation; float value = 0; };   // 0x18 bytes
    std::deque<Sample> history{};                 // 0x80
    std::byte _unkA8[72]{};
    int _unkF0 = -1;                              // 0xF0
    std::byte _unkF4[4]{};
    std::int64_t lastFrame{};                     // 0xF8
    int lastMode = -1;                            // 0x100
    std::byte _unk104[4]{};
    EnumSetting mode{};                           // 0x108
    float amount{};                               // 0x128
    float intensity{};                            // 0x12C
    float value{};                                // 0x130

    MotionBlur();
    std::string getName() override;  // 1 0x274460
    std::string getTranslationKey() override;  // 3 0x2745d0
    void onEnable() override;  // 11 0x274760
    void onDisable() override;  // 12 0x274760
    void onRenderLevel(void* ctx) override;  // 15 0x274870
};
#if defined(_MSC_VER)
ODERSO_OFFSET(MotionBlur, history, 0x80);
ODERSO_OFFSET(MotionBlur, _unkF0, 0xF0);
ODERSO_OFFSET(MotionBlur, lastFrame, 0xF8);
ODERSO_OFFSET(MotionBlur, lastMode, 0x100);
ODERSO_OFFSET(MotionBlur, mode, 0x108);
ODERSO_OFFSET(MotionBlur, amount, 0x128);
ODERSO_OFFSET(MotionBlur, intensity, 0x12C);
ODERSO_OFFSET(MotionBlur, value, 0x130);
#endif
