#include "Swing.h"
#include <algorithm>
#include <cmath>
#include <format>
#include "../core/Memory.h"
#include "../sdk/Game.h"

Swing::Swing() : Module(0, Category::Category0, XS("Custom attack swing animations")) {
    addBool(XS("Custom attack swing speed"), XS("Uses a custom attack swing speed value"), &customAttackSwingSpeed, false);
    addBool(XS("Ignore effects"), XS("Ignores speed multipliers by effects"), &ignoreEffects, false, [this] { return customAttackSwingSpeed; });
    addFloat(XS("Swing speed"), XS(""), &swingSpeed, 0.1666666716337204f, 0.009999999776482582f, 1.0f, [this] { return customAttackSwingSpeed; });
    addBool(XS("Sword Animations"), XS("Do you want to be able to chose custom sword animations"), &swordAnimations, false);
    mode.add(XS("Flux"), 0).add(XS("Windshield Wiper"), 1);
    addEnum(XS("Mode"), XS("Which type of swing do you wanna swing"), &mode, 0, [this] { return swordAnimations; });
    addBool(XS("Blockhit"), XS("When right-clicking with a sword, it will be displayed like you're blocking like in older Minecraft Java versions"), &blockhit, true);
}

// 0x217820
std::string Swing::getName() {
    return XS("Swing");
}

// 0x217970
std::string Swing::getTranslationKey() {
    return XS("mod.swing.name");
}

// 0x217e30
void Swing::onTick() {
    if (customAttackSwingSpeed) {
        if (!trackingSwing && sdk::getLocalPlayer()) {     // read only once, when the setting is enabled
            trackingSwing = true;
            swingTicks = sdk::backend().swingProgress;     // 0x191d20
            swinging = swingTicks > 0.0f;
        }
    } else {
        swinging = false;
        swingTicks = 0;
        trackingSwing = false;
    }
    const std::uintptr_t swing = memory::address(0x217c70), duration = memory::address(0x217d50);
    bool &a = patchedSwing(), &b = patchedDuration();
    if (blockhit) {
        if (!a && sdk::backend().mouseDown[1] && sdk::getLocalPlayer() && sdk::backend().mainHand && sdk::backend().mainHand->sword) {
            memory::nop(swing, 0x1C);
            a = true;
        }
        if (a && !sdk::backend().mouseDown[1]) { memory::patch(swing, savedSwing()); a = false; }
    }
    if (swordAnimations) {
        if (mode.selected == 1) {
            if (!b) { memory::nop(duration, 8); b = true; }
            if (!a || blockhit) return;
            memory::patch(swing, std::span(savedSwing()).first(5));   // 5 bytes out of 28: that is what the DLL does
            a = false;
            return;
        }
        if (mode.selected != 0) return;
        if (!a) { memory::nop(swing, 0x1C); a = true; }
    } else if (a) {
        memory::patch(swing, savedSwing());
        a = false;
    }
    if (b) { memory::patch(duration, savedDuration()); b = false; }
}

// 0x217ae0
void Swing::onEnable() {
    swinging = false;
    swingTicks = 0;
    memory::backup(memory::address(0x217c70), savedSwing());
    memory::backup(memory::address(0x217d50), savedDuration());
    patchedSwing() = patchedDuration() = false;
}

// 0x2182a0
void Swing::onDisable() {
    if (patchedSwing()) memory::patch(memory::address(0x217c70), savedSwing());
    if (patchedDuration()) memory::patch(memory::address(0x217d50), savedDuration());
}

// 0x218430
void Swing::onSendPacket(void* packet, bool* cancel) {
    // Animate (0x2C), action 1 = arm swing
    if (sdk::getPacketId(packet) == 0x2C && sdk::at<std::uint8_t>(packet, 0x38) == 1) {
        swinging = true;
        swingTicks = 0;
    }
}

std::array<std::uint8_t, 0x1C>& Swing::savedSwing() {
    static std::array<std::uint8_t, 0x1C> b{};
    return b;
}

std::array<std::uint8_t, 8>& Swing::savedDuration() {
    static std::array<std::uint8_t, 8> b{};
    return b;
}

bool& Swing::patchedSwing() {
    static bool b = false;
    return b;
}

bool& Swing::patchedDuration() {
    static bool b = false;
    return b;
}
