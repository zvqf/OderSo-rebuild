#pragma once
#include "../sdk/Game.h"
#include "../core/HudModule.h"

// vtable 0x7bdbd0, constructor 0x4d7180
class BlockOverlay final : public Module {
public:
    bool showThroughBlocks{};                     // 0x80
    std::byte _unk81[3]{};
    Color color{};                                // 0x84
    bool fullBlock{};                             // 0x94
    std::byte _unk95[3]{};
    std::string image = "overlay.png";            // 0x98

    BlockOverlay();
    std::string getName() override;  // 1 0x4d86d0
    std::string getTranslationKey() override;  // 3 0x4d8830
    void onEnable() override;  // 11 0x4d89c0
    void onRenderLevel(void* ctx) override;  // 15 0x4d9820
    void loadConfig(const Json& json) override;  // 18 0x4dab20
    void saveConfig(Json& json) override;  // 19 0x4db370
    static void face(const sdk::Box& box, int side);// 0xabf10
};
#if defined(_MSC_VER)
ODERSO_OFFSET(BlockOverlay, showThroughBlocks, 0x80);
ODERSO_OFFSET(BlockOverlay, color, 0x84);
ODERSO_OFFSET(BlockOverlay, fullBlock, 0x94);
ODERSO_OFFSET(BlockOverlay, image, 0x98);
#endif
