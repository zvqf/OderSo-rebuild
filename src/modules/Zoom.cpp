#include "Zoom.h"
#include <algorithm>
#include <cmath>
#include <format>
#include "../core/Memory.h"
#include "../sdk/Game.h"

Zoom::Zoom() : Module(0, Category::Category0, XS("Zoom in or out!")) {
    addBool(XS("Hold"), XS("Only active when holding keybind"), &hold, true);
    addFloat(XS("Strength"), XS("The initial zoom multiplier (lower = stronger zoom)"), &strength, 0.5f, 0.009999999776482582f, 1.0f);
    addBool(XS("Play sound on toggle"), XS("Plays the spyglass use/stop using sounds when toggling the module"), &playSoundOnToggle, false);
    addBool(XS("Animation"), XS("Animates the zooming"), &animation, true);
    addBool(XS("Animation on disable"), XS("Animation when disabling the mod"), &animationOnDisable, true, [this] { return animation; });
    addFloat(XS("Animation speed"), XS(""), &animationSpeed, 16.0f, 7.0f, 28.0f, [this] { return animation; });
    addBool(XS("Scroll"), XS("Scroll to increase/decrease Zoom strength"), &scroll, true);
    addBool(XS("Play sound on scroll"), XS("Plays the spyglass use/stop using sounds when scrolling"), &playSoundOnScroll, false, [this] { return scroll; });
    addFloat(XS("Scroll sensitivity"), XS(""), &scrollSensitivity, 0.05000000074505806f, 0.009999999776482582f, 0.25f, [this] { return scroll; });
    addBool(XS("Adjust camera sensitivity"), XS(""), &adjustCameraSensitivity, false);
    addBool(XS("Smooth camera"), XS("Smoothes camera movement"), &smoothCamera, false);
    addFloat(XS("Camera sensitivity multiplier"), XS(""), &cameraSensitivityMultiplier, 1.0f, 0.10000000149011612f, 5.0f, [this] { return smoothCamera; });
    addBool(XS("Hide hand"), XS("Hides the hands while Zoom is enabled"), &hideHand, false);
}

// 0x18e4b0
std::string Zoom::getName() {
    return XS("Zoom");
}

// 0x18e5f0
std::string Zoom::getTranslationKey() {
    return XS("mod.zoom.name");
}

// 0x18ff90
void Zoom::onKey(int k, bool down) {
    if (k != getKey()) return;
    if (hold ? !down : (down && enabled && !disabling)) {
        if (animation && animationOnDisable) { disabling = true; return; }   // laisse l'animation se terminer
    }
    if (down && disabling) enabled = false;                                  // enabled again during the animation
    applyState(down);
}

// 0x18e770
void Zoom::onEnable() {
    if (!animationOnDisable || !disabling) current = 1.0f;
    previousTarget = strength;
    scrollOffset = 0.0f;
    target = strength;
    disabling = false;
    if (hideHand) sdk::setBoolOption(0x1A6, true);
    if (playSoundOnToggle && sdk::getLocalPlayer()) sdk::playSound(0x159);
}

// 0x18eaf0
void Zoom::onDisable() {
    disabling = false;
    current = 1.0f;
    if (hideHand) sdk::setBoolOption(0x1A6, false);
    if (playSoundOnToggle && sdk::getLocalPlayer()) sdk::playSound(0x15A);
}

// 0x18ede0
void Zoom::onFrame() {
    const float t = animationSpeed * sdk::backend().deltaTime;
    if (disabling) {
        if (animation) {
            current = std::lerp(current, 1.0f, t);
            if (current < 0.995f) return;
            current = 1.0f;
            disabling = false;
        } else {
            current = target;
        }
        if (enabled) disable();
        return;
    }
    if (!animation) { current = target; return; }
    if (current == target) return;
    const bool up = current <= target;
    current = std::lerp(current, target, t);
    if (up ? current > target : current < target) current = target;
}

// 0x18e760
bool Zoom::isHold() {
    return hold;
}

// 0x18fce0
void Zoom::onScroll(bool down, bool* cancel) {
    if (!sdk::getLocalPlayer() || !scroll) return;
    if (playSoundOnScroll) sdk::playSound(0x15A - down);
    scrollOffset += down ? -scrollSensitivity : scrollSensitivity;
    *cancel = true;
    if (strength + scrollOffset <= 0.01f) scrollOffset = 0.01f - strength;
    else if (strength + scrollOffset >= 1.0f) scrollOffset = 1.0f - strength;
    previousTarget = target;
    target = strength + scrollOffset;
}

// 0x1909a0
void Zoom::onMouseButton(int button, bool down) {
    if (getKey() > 0 || translateMouseButton(button) != getKey() + 100) return;
    onKey(getKey(), down);
}

// 0x1912e0
void Zoom::onControllerButton(int button, bool down) {
    if (getKey() > 0 || button != getKey() + 50) return;
    onKey(getKey(), down);
}

// 0x18fcd0
void Zoom::vf36() {
    onFrame();
}
