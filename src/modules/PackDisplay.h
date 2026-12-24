#pragma once
#include <string>
#include <unordered_map>
#include "../core/HudModule.h"

// vtable 0x7ae990, constructor 0x28b170
class PackDisplay final : public HudModule {
public:
    EnumSetting font{};                           // 0xB0
    bool noBackground{};                          // 0xD0
    std::byte _unkD1[3]{};
    float size{};                                 // 0xD4
    bool switchPack{};                            // 0xD8
    std::byte _unkD9[3]{};
    int switchDelay{};                            // 0xDC
    int tick{};                                   // 0xE0
    int packIndex{};                              // 0xE4
    std::unordered_map<std::string, void*> icons{}; // 0xE8

    PackDisplay();
    std::string getName() override;  // 1 0x28cbe0
    std::string getTranslationKey() override;  // 3 0x28cd40
    void onTick() override;  // 8 0x28d070
    void onFrame() override;  // 13 0x28ced0
    void initPosition() override;  // 39 0x290400
    void render() override;  // 40 0x290690
    Vec2 getSize() override;  // 42 0x291700
    int fontId() const;                           
};
#if defined(_MSC_VER)
ODERSO_OFFSET(PackDisplay, font, 0xB0);
ODERSO_OFFSET(PackDisplay, noBackground, 0xD0);
ODERSO_OFFSET(PackDisplay, size, 0xD4);
ODERSO_OFFSET(PackDisplay, switchPack, 0xD8);
ODERSO_OFFSET(PackDisplay, switchDelay, 0xDC);
ODERSO_OFFSET(PackDisplay, tick, 0xE0);
ODERSO_OFFSET(PackDisplay, packIndex, 0xE4);
ODERSO_OFFSET(PackDisplay, icons, 0xE8);
#endif
