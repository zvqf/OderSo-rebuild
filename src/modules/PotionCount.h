#pragma once
#include "../core/HudModule.h"

// vtable 0x7a8540, constructor 0x1a58f0
class PotionCount final : public TextHudModule {
public:
    bool showItem{};                              // 0x148
    std::byte _unk149[3]{};
    int count{};                                  // 0x14C
    int tick{};                                   // 0x150

    PotionCount();
    std::string getName() override;  // 1 0x1aaf70
    std::string getTranslationKey() override;  // 3 0x1ab0d0
    void onTick() override;  // 8 0x1ab260
    void initPosition() override;  // 39 0x1ab630
    void render() override;  // 40 0x1ab670
    Vec2 getSize() override;  // 42 0x1ad5d0
    std::string getText() override;  // 45 0x1ace10
};
#if defined(_MSC_VER)
ODERSO_OFFSET(PotionCount, showItem, 0x148);
ODERSO_OFFSET(PotionCount, count, 0x14C);
ODERSO_OFFSET(PotionCount, tick, 0x150);
#endif
