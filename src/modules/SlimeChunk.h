#pragma once
#include "../core/HudModule.h"

// vtable 0x7a92d0, constructor 0x203fb0
class SlimeChunk final : public Module {
public:
    int radius{};                                 // 0x80
    bool fixedHeight{};                           // 0x84
    std::byte _unk85[3]{};
    float yPosition{};                            // 0x88
    float verticalCameraOffset{};                 // 0x8C
    Color color{};                                // 0x90
    Color outlineColor{};                         // 0xA0
    float outlineThickness{};                     // 0xB0

    SlimeChunk();
    std::string getName() override;  // 1 0x206900
    std::string getTranslationKey() override;  // 3 0x206a70
    void onRenderLevel(void* ctx) override;  // 15 0x206c00
};
#if defined(_MSC_VER)
ODERSO_OFFSET(SlimeChunk, radius, 0x80);
ODERSO_OFFSET(SlimeChunk, fixedHeight, 0x84);
ODERSO_OFFSET(SlimeChunk, yPosition, 0x88);
ODERSO_OFFSET(SlimeChunk, verticalCameraOffset, 0x8C);
ODERSO_OFFSET(SlimeChunk, color, 0x90);
ODERSO_OFFSET(SlimeChunk, outlineColor, 0xA0);
ODERSO_OFFSET(SlimeChunk, outlineThickness, 0xB0);
#endif
