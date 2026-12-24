#pragma once
#include "../core/HudModule.h"

// vtable 0x7aa540, constructor 0x2240b0
class ViewModel final : public Module {
public:
    bool swapHands{};                             // 0x80
    std::byte _unk81[3]{};
    float _unk84 = 1.0f;                          // 0x84
    std::byte _unk88[16]{};
    float _unk98 = 1.0f;                          // 0x98
    std::byte _unk9C[16]{};
    float _unkAC = 1.0f;                          // 0xAC
    std::byte _unkB0[16]{};
    float _unkC0 = 1.0f;                          // 0xC0
    bool translate{};                             // 0xC4
    bool scale{};                                 // 0xC5
    bool rotate{};                                // 0xC6
    std::byte _unkC7[1]{};
    float scalex{};                               // 0xC8
    float scaley{};                               // 0xCC
    float scalez{};                               // 0xD0
    float translatex{};                           // 0xD4
    float translatey{};                           // 0xD8
    float translatez{};                           // 0xDC
    float axisx{};                                // 0xE0
    float axisy{};                                // 0xE4
    float axisz{};                                // 0xE8

    ViewModel();
    std::string getName() override;  // 1 0x228c70
    std::string getTranslationKey() override;  // 3 0x228dd0
    std::vector<std::string> getAliases() override;  // 38 0x228f60
    void reset();                                 // button "Reset" (0x23fd80)
};
#if defined(_MSC_VER)
ODERSO_OFFSET(ViewModel, swapHands, 0x80);
ODERSO_OFFSET(ViewModel, _unk84, 0x84);
ODERSO_OFFSET(ViewModel, _unk98, 0x98);
ODERSO_OFFSET(ViewModel, _unkAC, 0xAC);
ODERSO_OFFSET(ViewModel, _unkC0, 0xC0);
ODERSO_OFFSET(ViewModel, translate, 0xC4);
ODERSO_OFFSET(ViewModel, scale, 0xC5);
ODERSO_OFFSET(ViewModel, rotate, 0xC6);
ODERSO_OFFSET(ViewModel, scalex, 0xC8);
ODERSO_OFFSET(ViewModel, scaley, 0xCC);
ODERSO_OFFSET(ViewModel, scalez, 0xD0);
ODERSO_OFFSET(ViewModel, translatex, 0xD4);
ODERSO_OFFSET(ViewModel, translatey, 0xD8);
ODERSO_OFFSET(ViewModel, translatez, 0xDC);
ODERSO_OFFSET(ViewModel, axisx, 0xE0);
ODERSO_OFFSET(ViewModel, axisy, 0xE4);
ODERSO_OFFSET(ViewModel, axisz, 0xE8);
#endif
