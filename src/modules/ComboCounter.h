#pragma once
#include "../core/HudModule.h"

// vtable 0x7b7eb0, constructor 0x3ca2c0
class ComboCounter final : public TextHudModule {
public:
    int combo{};                                  // 0x148
    bool _unk14C{};                               // 0x14C
    std::byte _unk14D[3]{};
    std::int64_t lastHitTime{};                   // 0x150
    std::int64_t lastTarget{};                    // 0x158
    bool waitingForHit{};                         // 0x160

    ComboCounter();
    std::string getName() override;  // 1 0x3ca500
    std::string getTranslationKey() override;  // 3 0x3ca660
    void onTick() override;  // 8 0x3ca810
    void onEnable() override;  // 11 0x3ca7f0
    void onReceivePacket(void* packet, bool* cancel) override;  // 23 0x3ca940
    void onAttack(void* target) override;  // 34 0x3ca990
    void initPosition() override;  // 39 0x3caaf0
    std::string getText() override;  // 45 0x3cad30
};
#if defined(_MSC_VER)
ODERSO_OFFSET(ComboCounter, combo, 0x148);
ODERSO_OFFSET(ComboCounter, _unk14C, 0x14C);
ODERSO_OFFSET(ComboCounter, lastHitTime, 0x150);
ODERSO_OFFSET(ComboCounter, lastTarget, 0x158);
ODERSO_OFFSET(ComboCounter, waitingForHit, 0x160);
#endif
