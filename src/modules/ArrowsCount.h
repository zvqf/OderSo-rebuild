#pragma once
#include "../core/HudModule.h"

// vtable 0x7bd200, constructor 0x4be5d0
class ArrowsCount final : public TextHudModule {
public:
    bool showItem{};                              // 0x148
    std::byte _unk149[3]{};
    int count{};                                  // 0x14C
    int tick{};                                   // 0x150

    ArrowsCount();
    std::string getName() override;  // 1 0x4bed90
    std::string getTranslationKey() override;  // 3 0x4beef0
    void onTick() override;  // 8 0x4bf080
    std::vector<std::string> getAliases() override;  // 38 0x4bf660
    void initPosition() override;  // 39 0x4bf870
    void render() override;  // 40 0x4bf8b0
    Vec2 getSize() override;  // 42 0x4c1100
    std::string getText() override;  // 45 0x4c09f0
};
#if defined(_MSC_VER)
ODERSO_OFFSET(ArrowsCount, showItem, 0x148);
ODERSO_OFFSET(ArrowsCount, count, 0x14C);
ODERSO_OFFSET(ArrowsCount, tick, 0x150);
#endif
