#pragma once
#include "../core/HudModule.h"

// vtable 0x7a8ee0, constructor 0x1e4370
class ServerDisplay final : public TextHudModule {
public:
    bool port{};                                  // 0x148

    ServerDisplay();
    std::string getName() override;  // 1 0x1e4fc0
    std::string getTranslationKey() override;  // 3 0x1e5130
    void initPosition() override;  // 39 0x1e52c0
    std::string getText() override;  // 45 0x1e5300
};
#if defined(_MSC_VER)
ODERSO_OFFSET(ServerDisplay, port, 0x148);
#endif
