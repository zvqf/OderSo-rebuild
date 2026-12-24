#include "RenderDistance.h"
#include <algorithm>
#include <cmath>
#include <format>
#include "../core/Memory.h"
#include "../sdk/Game.h"

RenderDistance::RenderDistance() : Module(0, Category::Category4, XS("Modifies Minecraft's render distance")) {
    addBool(XS("Display message"), XS("Sends a message when the render distance is changed through the increase/decrease key"), &displayMessage, true);
    addInt(XS("Change amount"), XS("How much the render distance should be changed when pressing the increase/decrease key"), &changeAmount, 1, 1, 10);
    addKeybind(XS("Increase key"), XS(""), &increaseKey, 0);
    addKeybind(XS("Decrease key"), XS(""), &decreaseKey, 0);
}

// 0x1b1130
std::string RenderDistance::getName() {
    return XS("RenderDistance");
}

// 0x1b1300
void RenderDistance::onTick() {
    // the DLL checks that a world is loaded (g_clientInstance + 0x1C0)
    if (!sdk::getLocalPlayer() || !current() || current()->value == lastDistance) return;
    lastDistance = current()->value;
    if (sdk::backend().applyRenderDistance) sdk::backend().applyRenderDistance();
}

// 0x1b13c0
void RenderDistance::onKeyEvent(int k, bool down, bool* cancel) {
    press(k, down, cancel);
}

// 0x1b12a0
void RenderDistance::onEnable() {
    if (current()) lastDistance = current()->value;
}

// 0x1b2070
void RenderDistance::onMouseEvent(int button, bool down, bool* cancel) {
    press(translateMouseButton(button) - 100, down, cancel);
}

// 0x1b2110
void RenderDistance::onControllerEvent(int button, bool down, bool* cancel) {
    press(button - 50, down, cancel);
}

sdk::IntOption* RenderDistance::current() const {
    if (sdk::backend().deferred) return deferredViewDistance;
    return sdk::backend().rayTracing ? rayTracedViewDistance : viewDistance;
}

void RenderDistance::press(int k, bool down, bool* cancel) {
    if (!down || !sdk::isInGameScreen()) return;
    if (k == increaseKey) change(changeAmount);
    else if (k == decreaseKey) change(-changeAmount);
    else return;
    *cancel = true;
}

void RenderDistance::change(int delta) {
    sdk::IntOption* o = current();
    if (!o) return;
    // Only ray tracing is limited to 8..28; otherwise the limits come from the game option.
    const bool fixedLimits = sdk::backend().rayTracing && !sdk::backend().deferred;
    const int lo = fixedLimits ? 8 : o->min, hi = fixedLimits ? 28 : o->max, before = o->value;
    o->value = delta > 0 ? std::min(before + delta, hi) : std::max(before + delta, lo);
    if (!displayMessage) return;
    if (o->value != before) sdk::log(std::format("{}Render distance: {}{}", "§a", "§f", o->value));
    else if (delta > 0) sdk::log(std::format("{}Reached maximum render distance: {}", "§c", hi));
    else sdk::log(std::format("{}Reached minimum render distance: {}", "§c", lo));
}
