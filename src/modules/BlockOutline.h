#pragma once
#include "../core/HudModule.h"

// vtable 0x7bda90, constructor 0x4d1f80
class BlockOutline final : public Module {
public:
    bool showThroughBlocks{};                     // 0x80
    bool rainbow{};                               // 0x81
    bool outline{};                               // 0x82
    std::byte _unk83[1]{};
    Color outlineColor{};                         // 0x84
    float outlineOpacity{};                       // 0x94
    float outlineSize{};                          // 0x98
    float lastOutlineSize{};                      // 0x9C
    bool overlay{};                               // 0xA0
    std::byte _unkA1[3]{};
    Color overlayColor{};                         // 0xA4
    float overlayOpacity{};                       // 0xB4
    bool dirty{};                                 // 0xB8

    BlockOutline();
    std::string getName() override;  // 1 0x4d54b0
    std::string getTranslationKey() override;  // 3 0x4d5610
    void onTick() override;  // 8 0x4d57c0
    void onEnable() override;  // 11 0x4d57a0
};
#if defined(_MSC_VER)
ODERSO_OFFSET(BlockOutline, showThroughBlocks, 0x80);
ODERSO_OFFSET(BlockOutline, rainbow, 0x81);
ODERSO_OFFSET(BlockOutline, outline, 0x82);
ODERSO_OFFSET(BlockOutline, outlineColor, 0x84);
ODERSO_OFFSET(BlockOutline, outlineOpacity, 0x94);
ODERSO_OFFSET(BlockOutline, outlineSize, 0x98);
ODERSO_OFFSET(BlockOutline, lastOutlineSize, 0x9C);
ODERSO_OFFSET(BlockOutline, overlay, 0xA0);
ODERSO_OFFSET(BlockOutline, overlayColor, 0xA4);
ODERSO_OFFSET(BlockOutline, overlayOpacity, 0xB4);
ODERSO_OFFSET(BlockOutline, dirty, 0xB8);
#endif
