#pragma once
#include <array>
#include "../core/HudModule.h"

// vtable 0x7adf90, constructor 0x275640
class Nametag final : public Module {
public:
    bool thirdPerson{};                           // 0x80
    bool ignoreF1{};                              // 0x81
    bool alwaysShowEntityTag{};                   // 0x82
    bool adjustYOffset{};                         // 0x83
    float yOffset{};                              // 0x84
    bool customTextColor{};                       // 0x88
    std::byte _unk89[3]{};
    Color textColor{};                            // 0x8C
    bool textShadow{};                            // 0x9C
    bool noBackground{};                          // 0x9D
    bool customBackgroundColor{};                 // 0x9E
    std::byte _unk9F[1]{};
    Color backgroundColor{};                      // 0xA0

    Nametag();
    std::string getName() override;  // 1 0x279860
    std::string getTranslationKey() override;  // 3 0x2799b0
    void onTick() override;  // 8 0x27a930
    void onEnable() override;  // 11 0x279b50
    void onDisable() override;  // 12 0x27ab70
    static std::array<std::array<std::uint8_t, 6>, 8>& saved();// 0x976e30
    static std::array<bool, 4>& applied();        // 0x976d6c: third person, always visible, without background, despite F1
    static std::uintptr_t site(int i, std::size_t& size);
    static void restore(int i);                   
    static void remove(int i);                    
};
#if defined(_MSC_VER)
ODERSO_OFFSET(Nametag, thirdPerson, 0x80);
ODERSO_OFFSET(Nametag, ignoreF1, 0x81);
ODERSO_OFFSET(Nametag, alwaysShowEntityTag, 0x82);
ODERSO_OFFSET(Nametag, adjustYOffset, 0x83);
ODERSO_OFFSET(Nametag, yOffset, 0x84);
ODERSO_OFFSET(Nametag, customTextColor, 0x88);
ODERSO_OFFSET(Nametag, textColor, 0x8C);
ODERSO_OFFSET(Nametag, textShadow, 0x9C);
ODERSO_OFFSET(Nametag, noBackground, 0x9D);
ODERSO_OFFSET(Nametag, customBackgroundColor, 0x9E);
ODERSO_OFFSET(Nametag, backgroundColor, 0xA0);
#endif
