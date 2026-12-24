#pragma once
#include <vector>
#include "../core/HudModule.h"

// vtable 0x7aedb0, constructor 0x295250
class PickUp final : public HudModule {
public:
    struct Entry { std::int64_t item = 0, time = 0; int count = 0; std::string name; };   // 0x38 bytes
    EnumSetting font{};                           // 0xB0
    float size{};                                 // 0xD0
    bool background{};                            // 0xD4
    std::byte _unkD5[3]{};
    Color backgroundColor{};                      // 0xD8
    bool shadow{};                                // 0xE8
    bool rainbowText{};                           // 0xE9
    std::byte _unkEA[2]{};
    Color textColor{};                            // 0xEC
    bool simpleNames{};                           // 0xFC
    bool showItem{};                              // 0xFD
    bool useRarityColor{};                        // 0xFE
    std::byte _unkFF[1]{};
    Vec2 lastSize{};                              // 0x100
    std::vector<Entry> entries{};                 // 0x108

    PickUp();
    std::string getName() override;  // 1 0x298810
    std::string getTranslationKey() override;  // 3 0x298970
    void onReceivePacket(void* packet, bool* cancel) override;  // 23 0x298b10
    void initPosition() override;  // 39 0x298d80
    void render() override;  // 40 0x299010
    void renderInEditor(bool selected) override;  // 41 0x29c130
    Vec2 getSize() override;  // 42 0x29c4b0
    std::size_t entryCount() const;               // 56-byte entries
    void drawEntry(const std::string& text, float left, float top, float height, unsigned rarity);// 0x29bd10
    std::string label(const Entry& e) const;      
};
#if defined(_MSC_VER)
ODERSO_OFFSET(PickUp, font, 0xB0);
ODERSO_OFFSET(PickUp, size, 0xD0);
ODERSO_OFFSET(PickUp, background, 0xD4);
ODERSO_OFFSET(PickUp, backgroundColor, 0xD8);
ODERSO_OFFSET(PickUp, shadow, 0xE8);
ODERSO_OFFSET(PickUp, rainbowText, 0xE9);
ODERSO_OFFSET(PickUp, textColor, 0xEC);
ODERSO_OFFSET(PickUp, simpleNames, 0xFC);
ODERSO_OFFSET(PickUp, showItem, 0xFD);
ODERSO_OFFSET(PickUp, useRarityColor, 0xFE);
ODERSO_OFFSET(PickUp, lastSize, 0x100);
ODERSO_OFFSET(PickUp, entries, 0x108);
#endif
