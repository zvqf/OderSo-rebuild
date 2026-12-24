#pragma once
#include "../sdk/Game.h"
#include "../core/HudModule.h"

// vtable 0x7ad3a0, constructor 0x240530
class LightOverlay final : public Module {
public:
    struct Spot { BlockPos at; sdk::LightPair light; };   // 0x10 bytes, at relative to the corner of the area
    std::vector<Spot> spots{};                    // 0x80
    bool dirty = true;                            // 0x98
    bool _unk99 = true;                           // 0x99
    std::byte _unk9A[2]{};
    BlockPos lastBlock = {0, -500, 0};            // 0x9C
    int radius{};                                 // 0xA8
    Color spawnColor{};                           // 0xAC
    Color nightColor{};                           // 0xBC
    Color litColor{};                             // 0xCC
    bool showMonsterSpawn{};                      // 0xDC
    bool showLightLevel{};                        // 0xDD
    bool ignoreSkyLight{};                        // 0xDE
    bool lastIgnoreSky{};                         // 0xDF

    LightOverlay();
    std::string getName() override;  // 1 0x2459e0
    std::string getTranslationKey() override;  // 3 0x245b40
    void onTick() override;  // 8 0x245d00
    void onEnable() override;  // 11 0x245cd0
    void onFrame() override;  // 13 0x2471f0
    void onRenderLevel(void* ctx) override;  // 15 0x246690
    void onReceivePacket(void* packet, bool* cancel) override;  // 23 0x247050
    void vf36() override;  // 36 0x18fcd0
};
#if defined(_MSC_VER)
ODERSO_OFFSET(LightOverlay, spots, 0x80);
ODERSO_OFFSET(LightOverlay, dirty, 0x98);
ODERSO_OFFSET(LightOverlay, _unk99, 0x99);
ODERSO_OFFSET(LightOverlay, lastBlock, 0x9C);
ODERSO_OFFSET(LightOverlay, radius, 0xA8);
ODERSO_OFFSET(LightOverlay, spawnColor, 0xAC);
ODERSO_OFFSET(LightOverlay, nightColor, 0xBC);
ODERSO_OFFSET(LightOverlay, litColor, 0xCC);
ODERSO_OFFSET(LightOverlay, showMonsterSpawn, 0xDC);
ODERSO_OFFSET(LightOverlay, showLightLevel, 0xDD);
ODERSO_OFFSET(LightOverlay, ignoreSkyLight, 0xDE);
ODERSO_OFFSET(LightOverlay, lastIgnoreSky, 0xDF);
#endif
