#pragma once
#include "../core/HudModule.h"

// vtable 0x7ae350, constructor 0x27eaf0
class NoAnimTextures final : public Module {
public:
    bool throttleUpdates{};                       // 0x80
    std::byte _unk81[3]{};
    int updatesPerSecond{};                       // 0x84

    NoAnimTextures();
    std::string getName() override;  // 1 0x27f880
    std::string getTranslationKey() override;  // 3 0x27f9f0
};
#if defined(_MSC_VER)
ODERSO_OFFSET(NoAnimTextures, throttleUpdates, 0x80);
ODERSO_OFFSET(NoAnimTextures, updatesPerSecond, 0x84);
#endif
