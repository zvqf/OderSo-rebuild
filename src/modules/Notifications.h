#pragma once
#include <cstdint>
#include <string>
#include <vector>
#include "../core/HudModule.h"

// vtable 0x7ae710, constructor 0x2868e0
class Notifications final : public Module {
public:
    bool shadow{};                                // 0x80
    bool rainbowText{};                           // 0x81
    std::byte _unk82[2]{};
    Color textColor{};                            // 0x84
    Color backgroundColor{};                      // 0x94
    bool outline{};                               // 0xA4
    std::byte _unkA5[3]{};
    float outlineSize{};                          // 0xA8
    Color outlineColor{};                         // 0xAC
    Color progressColor{};                        // 0xBC

    Notifications();
    std::string getName() override;  // 1 0x289550
    std::string getTranslationKey() override;  // 3 0x2896c0

    struct Bubble {                               // 0x5b4cc0
        std::string title, text; bool always;     // shown even if the module is disabled
        float left, total; std::int64_t since = 0; bool alive = true;
        float goal = 1, progress = 0; bool entering = false, leaving = false; float offset = -1;
        void slide(float seconds, float width);   // 0xbe920
    };
    std::vector<Bubble> bubbles;                  // g_client + 0xC0 in the original
    void push(const std::string& title, const std::string& text, float seconds, bool always = true);   // 0x50b290
    void drawBubbles();                           // end of 0x52e290
};
#if defined(_MSC_VER)
ODERSO_OFFSET(Notifications, shadow, 0x80);
ODERSO_OFFSET(Notifications, rainbowText, 0x81);
ODERSO_OFFSET(Notifications, textColor, 0x84);
ODERSO_OFFSET(Notifications, backgroundColor, 0x94);
ODERSO_OFFSET(Notifications, outline, 0xA4);
ODERSO_OFFSET(Notifications, outlineSize, 0xA8);
ODERSO_OFFSET(Notifications, outlineColor, 0xAC);
ODERSO_OFFSET(Notifications, progressColor, 0xBC);
#endif
