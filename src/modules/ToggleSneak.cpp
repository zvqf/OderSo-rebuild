#include "ToggleSneak.h"
#include <algorithm>
#include <cmath>
#include <format>
#include "../core/Memory.h"
#include "../sdk/Game.h"

ToggleSneak::ToggleSneak() : TextHudModule(0, Category::Category1, XS("Toggles the sneak state when pressing the sneak key")) {
    addBool(XS("Always sneak"), XS("Always sneaks"), &alwaysSneak, false);
    addBool(XS("Hide text"), XS("Hides the sneak state text"), &hideText, false);
}

// 0x21f090
std::string ToggleSneak::getName() {
    return XS("ToggleSneak");
}

// 0x21f1f0
std::string ToggleSneak::getTranslationKey() {
    return XS("mod.toggle_sneak.name");
}

// 0x21f380
void ToggleSneak::onTick() {
    if (!sdk::getLocalPlayer()) return;
    const bool on = alwaysSneak || toggled || sdk::isActionDown(sdk::Action::Sneak);
    std::uint16_t& f = sdk::moveFlags();
    f = on ? f | sdk::MoveSneak : f & ~sdk::MoveSneak;
}

// 0x21f6e0
void ToggleSneak::onKeyEvent(int k, bool down, bool* cancel) {
    if (!down || sdk::backend().device != sdk::InputDevice::KeyboardMouse || !sdk::isInGameScreen()) return;
    if (k == sdk::getActionKey(sdk::Action::Sneak)) toggled = !toggled;
}

// 0x21f640
void ToggleSneak::onDisable() {
    toggled = false;
    if (!sdk::getLocalPlayer()) return;
    sdk::moveFlags() &= ~sdk::MoveSneak;
}

// 0x21f7a0
void ToggleSneak::onControllerButton(int button, bool down) {
    if (!down || sdk::backend().device != sdk::InputDevice::Gamepad || !sdk::isInGameScreen()) return;
    if (sdk::isActionButton(sdk::Action::Sneak, button)) toggled = !toggled;
}

// 0x21f820
std::vector<std::string> ToggleSneak::getAliases() {
    return {XS("autosneak")};
}

// 0x21fa30
void ToggleSneak::initPosition() {
    if (x != -1.0f || y != -1.0f) return;
    x = 2.0f;
    y = 185.0f;
}

// 0x220300
void ToggleSneak::render() {
    if (hideText && !inEditor) return;
    TextHudModule::render();
}

// 0x220320
void ToggleSneak::renderInEditor(bool selected) {
    inEditor = true;
    render();
    if (selected) drawEditorOverlay();
    inEditor = false;
}

// 0x21fa70
std::string ToggleSneak::getText() {
    const char* state = XS(" (Off)");
    const auto device = sdk::backend().device;
    const bool held = (device == sdk::InputDevice::KeyboardMouse || device == sdk::InputDevice::Gamepad) && sdk::isActionDown(sdk::Action::Sneak);
    if (alwaysSneak) state = XS(" (Auto)");
    else if (held) state = XS(" (Key held)");
    else if (toggled) state = XS(" (Toggled)");
    return bracketed(std::string(XS("Sneaking" )) + state);
}
