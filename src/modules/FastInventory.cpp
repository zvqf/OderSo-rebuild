#include "FastInventory.h"
#include <algorithm>
#include <cmath>
#include <format>
#include "../core/Memory.h"
#include "../sdk/Game.h"

FastInventory::FastInventory() : Module(0, Category::Category3, XS("Opens the inventory client-side")) {
}

// 0x2debb0
std::string FastInventory::getName() {
    return XS("FastInventory");
}

// 0x2ded20
std::string FastInventory::getTranslationKey() {
    return XS("mod.fast_inventory.name");
}

// 0x2deeb0
void FastInventory::onEnable() {
    _unk80 = _unk81 = false;
    _unk82 = 0xFF;
}

// 0x2deed0
void FastInventory::onSendPacket(void* packet, bool* cancel) {
    const int id = sdk::getPacketId(packet);
    if (id == 0x21) {                                       // Interact
        if (sdk::at<std::uint8_t>(packet, 0x30) != 6) return;   // 6 = ouvrir l'inventaire
        if (!sdk::getLocalPlayer() || sdk::at<std::int64_t>(packet, 0x38) != sdk::backend().localRuntimeId) return;
        if (_unk82 != 0xFF) *cancel = true;                 // the server still thinks it is open
        _unk80 = false;
        const Vec3 at = sdk::getPlayerPosition();
        if (sdk::backend().openInventory) sdk::backend().openInventory({int(std::floor(at.x)), int(std::floor(at.y - 1.62f)), int(std::floor(at.z))});
        _unk80 = true;
    } else if (id == 0x2F) {                                // ContainerClose
        if (sdk::at<std::int8_t>(packet, 0x31) != -9 || _unk81) return;
        if (_unk82 != 0xFF) {
            sdk::at<std::uint8_t>(packet, 0x30) = _unk82;   // real window number
            _unk82 = 0xFF;
        } else if (_unk80) {                                // closed before the server answered
            _unk81 = true;
            *cancel = true;
        }
    }
}

// 0x2df480
void FastInventory::onReceivePacket(void* packet, bool* cancel) {
    if (sdk::getPacketId(packet) != 0x2E || !_unk80) return;   // ContainerOpen attendu
    if (sdk::at<std::int8_t>(packet, 0x31) != -1) {          // another container arrives: refused while the inventory is open
        if (_unk82 == 0xFF) return;
        *cancel = true;
        if (sdk::backend().closeContainer) sdk::backend().closeContainer(sdk::at<std::uint8_t>(packet, 0x30), sdk::at<std::int8_t>(packet, 0x31));
        return;
    }
    _unk80 = false;
    _unk82 = sdk::at<std::uint8_t>(packet, 0x30);
    *cancel = true;                                         // the window is already shown
    if (!_unk81) return;
    if (sdk::backend().closeContainer) sdk::backend().closeContainer(_unk82, -1);
    _unk81 = false;
    _unk82 = 0xFF;
}
