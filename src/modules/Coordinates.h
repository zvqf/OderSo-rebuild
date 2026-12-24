#pragma once
#include "../core/HudModule.h"

// vtable 0x7b8300, constructor 0x3d8c20
class Coordinates final : public TextHudModule {
public:
    EnumSetting separator{};                      // 0x148
    int copyCoords{};                             // 0x168
    bool copied{};                                // 0x16C
    bool showInChat{};                            // 0x16D
    bool showX{};                                 // 0x16E
    bool showY{};                                 // 0x16F
    bool showZ{};                                 // 0x170
    std::byte _unk171[3]{};
    bool decimal{};                               // 0x174

    Coordinates();
    std::string getName() override;  // 1 0x3dbea0
    std::string getTranslationKey() override;  // 3 0x3dc000
    void initPosition() override;  // 39 0x3dc190
    void render() override;  // 40 0x3dc1d0
    bool shouldRender() override;  // 44 0x3dc950
    std::string getText() override;  // 45 0x3dcbd0
};
#if defined(_MSC_VER)
ODERSO_OFFSET(Coordinates, separator, 0x148);
ODERSO_OFFSET(Coordinates, copyCoords, 0x168);
ODERSO_OFFSET(Coordinates, copied, 0x16C);
ODERSO_OFFSET(Coordinates, showInChat, 0x16D);
ODERSO_OFFSET(Coordinates, showX, 0x16E);
ODERSO_OFFSET(Coordinates, showY, 0x16F);
ODERSO_OFFSET(Coordinates, showZ, 0x170);
ODERSO_OFFSET(Coordinates, decimal, 0x174);
#endif
