#include "ItemPhysics.h"
#include <algorithm>
#include <cmath>
#include <format>
#include "../core/Memory.h"
#include "../sdk/Game.h"

ItemPhysics::ItemPhysics() : Module(0, Category::Category0, XS("Changes rotation behavior of dropped items")) {
    addFloat(XS("Speed"), XS("Rotation speed"), &speed, 8.0f, 3.0f, 15.0f);
    addFloat(XS("X mul"), XS("Rotation multiplier for the X axis"), &xMul, 18.0f, 7.0f, 30.0f);
    addFloat(XS("Y mul"), XS("Rotation multiplier for the Y axis"), &yMul, 16.0f, 7.0f, 30.0f);
    addFloat(XS("Z mul"), XS("Rotation multiplier for the Z axis"), &zMul, 18.0f, 7.0f, 30.0f);
    addBool(XS("Preserve rotation"), XS("Preserves the rotation after the item hits the ground"), &preserveRotation, false);
    addBool(XS("Smooth rotations"), XS("Smooth rotations when items land on ground and flatten"), &smoothRotations, true, [this] { return !preserveRotation; });
}

// 0x36e6e0
std::string ItemPhysics::getName() {
    return XS("ItemPhysics");
}

// 0x36e840
std::string ItemPhysics::getTranslationKey() {
    return XS("mod.item_physics.name");
}

// 0x36f890
void ItemPhysics::onEnable() {
    memory::backup(memory::address(0x36f960), savedCode());
    memory::nop(memory::address(0x36f960), 0x18);
}

// 0x36fa40
void ItemPhysics::onDisable() {
    memory::patch(memory::address(0x36f960), savedCode());
    // The DLL then clears the EnTT storage 0xeb873e36 of the world (item positions already computed).
    if (sdk::getLocalPlayer() && sdk::backend().clearItemRotations) sdk::backend().clearItemRotations();
}

std::array<std::uint8_t, 0x18>& ItemPhysics::savedCode() {
    static std::array<std::uint8_t, 0x18> code{};
    return code;
}
