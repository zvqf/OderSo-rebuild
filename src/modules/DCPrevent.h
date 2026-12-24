#pragma once
#include "../core/HudModule.h"

// vtable 0x7b8750, constructor 0x3ec770
class DCPrevent final : public Module {
public:
    int delay{};                                  // 0x80
    std::byte _unk84[4]{};
    std::int64_t lastLeft{};                      // 0x88
    std::int64_t lastRight{};                     // 0x90

    DCPrevent();
    std::string getName() override;  // 1 0x3ecf60
    std::string getTranslationKey() override;  // 3 0x3ed0c0
    void onEnable() override;  // 11 0x3ed250
};
#if defined(_MSC_VER)
ODERSO_OFFSET(DCPrevent, delay, 0x80);
ODERSO_OFFSET(DCPrevent, lastLeft, 0x88);
ODERSO_OFFSET(DCPrevent, lastRight, 0x90);
#endif
