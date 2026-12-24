#pragma once
#include "../core/HudModule.h"

// vtable 0x7b2030, constructor 0x2bb950
class EntityCulling final : public Module {
public:
    bool ignorePlayers{};                         // 0x80
    bool checkFeet{};                             // 0x81
    bool checkHead{};                             // 0x82
    std::byte _unk83[1]{};
    float minimumDistance{};                      // 0x84
    float maxHitboxWidth{};                       // 0x88
    float maxHitboxHeight{};                      // 0x8C
    float maxHitboxLength{};                      // 0x90

    EntityCulling();
    std::string getName() override;  // 1 0x2bfdb0
    std::string getTranslationKey() override;  // 3 0x2bff20
};
#if defined(_MSC_VER)
ODERSO_OFFSET(EntityCulling, ignorePlayers, 0x80);
ODERSO_OFFSET(EntityCulling, checkFeet, 0x81);
ODERSO_OFFSET(EntityCulling, checkHead, 0x82);
ODERSO_OFFSET(EntityCulling, minimumDistance, 0x84);
ODERSO_OFFSET(EntityCulling, maxHitboxWidth, 0x88);
ODERSO_OFFSET(EntityCulling, maxHitboxHeight, 0x8C);
ODERSO_OFFSET(EntityCulling, maxHitboxLength, 0x90);
#endif
