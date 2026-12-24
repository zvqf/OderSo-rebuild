#include "ModernKeyHandling.h"
#include <algorithm>
#include <cmath>
#include <format>
#include "../core/Memory.h"
#include "../sdk/Game.h"
#include "../core/ModuleManager.h"

ModernKeyHandling::ModernKeyHandling() : Module(0, Category::Category1, XS("Continues movement when closing GUIs when their respective keys are pressed")) {
}

// 0x26cd30
std::string ModernKeyHandling::getName() {
    return XS("ModernKeyHandling");
}

// 0x26cec0
std::string ModernKeyHandling::getTranslationKey() {
    return XS("mod.modern_key_handling.name");
}

// 0x26d050
void ModernKeyHandling::onEnable() {
    const Module* menu = ModuleManager::instance->find(XS("ClickGui"));
    savedModern = menu && menu->enabled;
    gameHasInput = sdk::backend().gameHasInput;             // 0x193a20
}

// 0x26d130
void ModernKeyHandling::onFrame() {
    if (sdk::backend().device != sdk::InputDevice::KeyboardMouse) return;
    const bool active = sdk::backend().gameHasInput;        // 0x193a20
    if (active == gameHasInput) return;
    gameHasInput = active;
    if (!active) return;
    // back in game, keys still held are released then pressed again
    for (const sdk::GameKey k : {sdk::KeyJump, sdk::KeySprint, sdk::KeySneak, sdk::KeyForward, sdk::KeyBack, sdk::KeyLeft, sdk::KeyRight}) {
        if (!sdk::backend().gameKeyHeld || !sdk::backend().gameKeyHeld(k)) continue;
        sdk::backend().sendKey(sdk::getGameKey(k), false);
        sdk::backend().sendKey(sdk::getGameKey(k), true);
    }
}

// 0x18fcd0
void ModernKeyHandling::vf36() {
    onFrame();
}
