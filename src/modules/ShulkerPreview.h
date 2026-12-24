#pragma once
#include <optional>
#include <vector>
#include "../sdk/Game.h"
#include "../core/HudModule.h"

// vtable 0x7a9050, constructor 0x1e5f20
class ShulkerPreview final : public Module {
public:
    bool showShulkerName{};                       // 0x80
    bool color{};                                 // 0x81
    bool colorSlots{};                            // 0x82
    std::byte _unk83[5]{};
    EnumSetting backgroundColor{};                // 0x88
    EnumSetting slotColor{};                      // 0xA8
    bool holdKey{};                               // 0xC8
    std::byte _unkC9[3]{};
    int keycode{};                                // 0xCC
    int hoveredSlot = -1;                         // 0xD0
    std::byte _unkD4[4]{};
    std::vector<std::optional<sdk::ItemStack>> items{}; // 0xD8
    std::byte _unkF0[4080]{};
    Color tint{1, 1, 1, 1};                       // 0x10E0
    Color slotTint{1, 1, 1, 1};                   // 0x10F0
    std::byte _unk1100[1352]{};
    std::string title{};                          // 0x1648
    bool showOriginalTooltip{};                   // 0x1668
    bool shown{};                                 // 0x1669

    ShulkerPreview();
    std::string getName() override;  // 1 0x1effa0
    std::string getTranslationKey() override;  // 3 0x1f0110
    void onEnable() override;  // 11 0x1f02a0
    void onFrame() override;  // 13 0x1f2d60
    void onTooltip(void* a, void* b) override;  // 26 0x1f2f90
    static Color dye(const std::string& item);    // table 0x1118, by color name
};
#if defined(_MSC_VER)
ODERSO_OFFSET(ShulkerPreview, showShulkerName, 0x80);
ODERSO_OFFSET(ShulkerPreview, color, 0x81);
ODERSO_OFFSET(ShulkerPreview, colorSlots, 0x82);
ODERSO_OFFSET(ShulkerPreview, backgroundColor, 0x88);
ODERSO_OFFSET(ShulkerPreview, slotColor, 0xA8);
ODERSO_OFFSET(ShulkerPreview, holdKey, 0xC8);
ODERSO_OFFSET(ShulkerPreview, keycode, 0xCC);
ODERSO_OFFSET(ShulkerPreview, hoveredSlot, 0xD0);
ODERSO_OFFSET(ShulkerPreview, items, 0xD8);
ODERSO_OFFSET(ShulkerPreview, tint, 0x10E0);
ODERSO_OFFSET(ShulkerPreview, slotTint, 0x10F0);
ODERSO_OFFSET(ShulkerPreview, title, 0x1648);
ODERSO_OFFSET(ShulkerPreview, showOriginalTooltip, 0x1668);
ODERSO_OFFSET(ShulkerPreview, shown, 0x1669);
#endif
