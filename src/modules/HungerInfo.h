#pragma once
#include <array>
#include <vector>
#include "../sdk/Game.h"
#include "../core/HudModule.h"

// vtable 0x7b3250, constructor 0x362100
class HungerInfo final : public Module {
public:
    bool saturation{};                            // 0x80
    bool foodPreview{};                           // 0x81
    bool exhaustion{};                            // 0x82
    std::byte _unk83[1]{};
    Color saturationColor{};                      // 0x84
    std::byte _unk94[304]{};
    int outlineWidth = 9;                         // 0x1C4
    int outlineHeight = 9;                        // 0x1C8
    std::byte _unk1CC[4]{};
    std::vector<std::uint8_t> outline{};          // 0x1D0

    HungerInfo();
    std::string getName() override;  // 1 0x3647f0
    std::string getTranslationKey() override;  // 3 0x364960
    void onRender14(void* ctx) override;  // 14 0x3651c0
    static float covered(float points);           
    void updateOutline();                         // 0x3662c0
    void drawOutline(Vec2 at, float amount) const;// 0x3680c0
    static void drawIcons(const sdk::HungerBar::Icon& icon, const std::array<bool, 10>& shown, float alpha);// 0x3682c0
    static void drawGain(const sdk::HungerBar::Icon& icon, float before, float after, int part, float alpha);// 0x367550
    static void drawCured(float hunger, float alpha);// 0x3677b0
    static void drawExhaustion();                 // 0x367090
    void drawSaturation(float before, float after, float alpha) const;// 0x3678f0
};
#if defined(_MSC_VER)
ODERSO_OFFSET(HungerInfo, saturation, 0x80);
ODERSO_OFFSET(HungerInfo, foodPreview, 0x81);
ODERSO_OFFSET(HungerInfo, exhaustion, 0x82);
ODERSO_OFFSET(HungerInfo, saturationColor, 0x84);
ODERSO_OFFSET(HungerInfo, outlineWidth, 0x1C4);
ODERSO_OFFSET(HungerInfo, outlineHeight, 0x1C8);
ODERSO_OFFSET(HungerInfo, outline, 0x1D0);
#endif
