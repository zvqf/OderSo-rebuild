#pragma once
#include "../core/HudModule.h"

// vtable 0x7b25a0, constructor 0x2de980
class FastInventory final : public Module {
public:
    bool _unk80{};                                // 0x80
    bool _unk81{};                                // 0x81
    std::uint8_t _unk82 = 0xFF;                   // 0x82

    FastInventory();
    std::string getName() override;  // 1 0x2debb0
    std::string getTranslationKey() override;  // 3 0x2ded20
    void onEnable() override;  // 11 0x2deeb0
    void onSendPacket(void* packet, bool* cancel) override;  // 22 0x2deed0
    void onReceivePacket(void* packet, bool* cancel) override;  // 23 0x2df480
};
#if defined(_MSC_VER)
ODERSO_OFFSET(FastInventory, _unk80, 0x80);
ODERSO_OFFSET(FastInventory, _unk81, 0x81);
ODERSO_OFFSET(FastInventory, _unk82, 0x82);
#endif
