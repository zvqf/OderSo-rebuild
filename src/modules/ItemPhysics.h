#pragma once
#include <array>
#include "../core/HudModule.h"

// vtable 0x7b3610, constructor 0x36c0d0
class ItemPhysics final : public Module {
public:
    float speed{};                                // 0x80
    float xMul{};                                 // 0x84
    float yMul{};                                 // 0x88
    float zMul{};                                 // 0x8C
    bool preserveRotation{};                      // 0x90
    bool smoothRotations{};                       // 0x91

    ItemPhysics();
    std::string getName() override;  // 1 0x36e6e0
    std::string getTranslationKey() override;  // 3 0x36e840
    void onEnable() override;  // 11 0x36f890
    void onDisable() override;  // 12 0x36fa40
    static std::array<std::uint8_t, 0x18>& savedCode();// global 0x9771c0
};
#if defined(_MSC_VER)
ODERSO_OFFSET(ItemPhysics, speed, 0x80);
ODERSO_OFFSET(ItemPhysics, xMul, 0x84);
ODERSO_OFFSET(ItemPhysics, yMul, 0x88);
ODERSO_OFFSET(ItemPhysics, zMul, 0x8C);
ODERSO_OFFSET(ItemPhysics, preserveRotation, 0x90);
ODERSO_OFFSET(ItemPhysics, smoothRotations, 0x91);
#endif
