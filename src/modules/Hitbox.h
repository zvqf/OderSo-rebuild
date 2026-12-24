#pragma once
#include "../sdk/Game.h"
#include "../core/HudModule.h"

// vtable 0x7b2e60, constructor 0x2e7fb0
class Hitbox final : public Module {
public:
    bool mobs{};                                  // 0x80
    bool projectiles{};                           // 0x81
    bool items{};                                 // 0x82
    bool viewDir{};                               // 0x83
    float viewLength{};                           // 0x84
    bool eye{};                                   // 0x88
    bool rainbow{};                               // 0x89
    std::byte _unk8A[2]{};
    Color color{};                                // 0x8C
    bool hitHelper{};                             // 0x9C
    std::byte _unk9D[3]{};
    Color hitHelperColor{};                       // 0xA0
    float opacity{};                              // 0xB0
    std::byte _unkB4[4]{};
    std::int64_t lastTarget{};                    // 0xB8

    Hitbox();
    std::string getName() override;  // 1 0x2ec110
    std::string getTranslationKey() override;  // 3 0x2ec270
    void onRenderLevel(void* ctx) override;  // 15 0x2eccb0
    void drawActor(const sdk::ActorView& a);      // 0x2ec410
};
#if defined(_MSC_VER)
ODERSO_OFFSET(Hitbox, mobs, 0x80);
ODERSO_OFFSET(Hitbox, projectiles, 0x81);
ODERSO_OFFSET(Hitbox, items, 0x82);
ODERSO_OFFSET(Hitbox, viewDir, 0x83);
ODERSO_OFFSET(Hitbox, viewLength, 0x84);
ODERSO_OFFSET(Hitbox, eye, 0x88);
ODERSO_OFFSET(Hitbox, rainbow, 0x89);
ODERSO_OFFSET(Hitbox, color, 0x8C);
ODERSO_OFFSET(Hitbox, hitHelper, 0x9C);
ODERSO_OFFSET(Hitbox, hitHelperColor, 0xA0);
ODERSO_OFFSET(Hitbox, opacity, 0xB0);
ODERSO_OFFSET(Hitbox, lastTarget, 0xB8);
#endif
