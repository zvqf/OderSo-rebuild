#pragma once
#include "../core/HudModule.h"

// vtable 0x7aef20, constructor 0x29c560
class Ping final : public TextHudModule {
public:
    bool dynamicColor{};                          // 0x148
    std::byte _unk149[3]{};
    Color lowPingColor{};                         // 0x14C
    Color mediumPingColor{};                      // 0x15C
    Color highPingColor{};                        // 0x16C
    Color veryHighPingColor{};                    // 0x17C

    Ping();
    std::string getName() override;  // 1 0x29e4b0
    std::string getTranslationKey() override;  // 3 0x29e5f0
    void initPosition() override;  // 39 0x1e52c0
    void render() override;  // 40 0x29e760
    std::string getText() override;  // 45 0x29fd40
};
#if defined(_MSC_VER)
ODERSO_OFFSET(Ping, dynamicColor, 0x148);
ODERSO_OFFSET(Ping, lowPingColor, 0x14C);
ODERSO_OFFSET(Ping, mediumPingColor, 0x15C);
ODERSO_OFFSET(Ping, highPingColor, 0x16C);
ODERSO_OFFSET(Ping, veryHighPingColor, 0x17C);
#endif
