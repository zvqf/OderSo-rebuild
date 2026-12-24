#include "Freelook.h"
#include <algorithm>
#include <cmath>
#include <format>
#include "../core/Memory.h"
#include "../sdk/Game.h"

Freelook::Freelook() : Module(0, Category::Category0, XS("Look around freely without moving your rotation.")) {
    addBool(XS("Hold"), XS("Only active when holding keybind"), &hold, true);
    perspective.add(XS("Back"), 0).add(XS("Front"), 1);
    addEnum(XS("Perspective"), XS(""), &perspective, 0);
}

// 0x2e1860
std::string Freelook::getName() {
    return XS("Freelook");
}

// 0x2e19b0
std::string Freelook::getTranslationKey() {
    return XS("mod.freelook.name");
}

// 0x2e1ca0
void Freelook::onTick() {
    if (sdk::getLocalPlayer() && !active) saveRotation();
}

// 0x2e1b40
void Freelook::onEnable() {
    if (!sdk::getLocalPlayer()) return;
    saveRotation();
}

// 0x2e1c90
void Freelook::onDisable() {
    active = false;
}

// 0x2e1e00
bool Freelook::isHold() {
    return hold;
}

// 0x2e1e10
void Freelook::onSendPacket(void* packet, bool* cancel) {
    // PlayerAuthInput (0x90): the server keeps seeing the rotation from before free look
    if (sdk::getPacketId(packet) == 0x90) {
        sdk::at<float>(packet, 0x74) = savedPitch;
        sdk::at<float>(packet, 0x78) = savedYaw;
        sdk::at<float>(packet, 0x7C) = savedHeadYaw;
    }
}

void Freelook::saveRotation() {
    savedPlayerRotation = sdk::backend().playerRotation;
    const Vec3 c = sdk::backend().cameraAngles;
    savedPitch = c.x;
    savedYaw = c.y;
    savedHeadYaw = c.z;
    active = true;
}
