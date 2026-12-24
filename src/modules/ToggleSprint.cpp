#include "ToggleSprint.h"
#include <algorithm>
#include <cmath>
#include <format>
#include "../core/Memory.h"
#include "../sdk/Game.h"

ToggleSprint::ToggleSprint() : TextHudModule(0, Category::Category1, XS("Toggles the sprint state when pressing the sprint key")) {
    addBool(XS("Always sprint"), XS("Always sprints"), &alwaysSprint, false);
    addBool(XS("Hide text"), XS("Hides the sprint state text"), &hideText, false);
}

// 0x2210b0
std::string ToggleSprint::getName() {
    return XS("ToggleSprint");
}

// 0x221210
std::string ToggleSprint::getTranslationKey() {
    return XS("mod.toggle_sprint.name");
}

// 0x2213a0
void ToggleSprint::onTick() {
    if (!sdk::getLocalPlayer()) return;
    const bool on = alwaysSprint || toggled || sdk::isActionDown(sdk::Action::Sprint);
    std::uint16_t& f = sdk::moveFlags();
    f = on ? f | sdk::MoveSprint : f & ~sdk::MoveSprint;
}

// 0x2215b0
void ToggleSprint::onKeyEvent(int k, bool down, bool* cancel) {
    if (!down || sdk::backend().device != sdk::InputDevice::KeyboardMouse || !sdk::isInGameScreen()) return;
    if (k == sdk::getActionKey(sdk::Action::Sprint)) toggled = !toggled;
}

// 0x221510
void ToggleSprint::onDisable() {
    toggled = false;
    if (!sdk::getLocalPlayer()) return;
    sdk::moveFlags() &= ~sdk::MoveSprint;
}

// 0x221670
void ToggleSprint::onControllerButton(int button, bool down) {
    if (!down || sdk::backend().device != sdk::InputDevice::Gamepad || !sdk::isInGameScreen()) return;
    if (sdk::isActionButton(sdk::Action::Sprint, button)) toggled = !toggled;
}

// 0x2216d0
std::vector<std::string> ToggleSprint::getAliases() {
    return {XS("autosprint")};
}

// 0x1ab630
void ToggleSprint::initPosition() {
    if (x != -1.0f || y != -1.0f) return;
    x = 2.0f;
    y = 175.0f;
}

// 0x220300
void ToggleSprint::render() {
    if (hideText && !inEditor) return;
    TextHudModule::render();
}

// 0x220320
void ToggleSprint::renderInEditor(bool selected) {
    inEditor = true;
    render();
    if (selected) drawEditorOverlay();
    inEditor = false;
}

// 0x2218f0
std::string ToggleSprint::getText() {
    const char* state = XS(" (Off)");
    const auto device = sdk::backend().device;
    const bool held = (device == sdk::InputDevice::KeyboardMouse || device == sdk::InputDevice::Gamepad) && sdk::isActionDown(sdk::Action::Sprint);
    if (alwaysSprint) state = XS(" (Auto)");
    else if (held) state = XS(" (Key held)");
    else if (toggled) state = XS(" (Toggled)");
    return bracketed(std::string(XS("Sprinting" )) + state);
}
