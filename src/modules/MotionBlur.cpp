#include "MotionBlur.h"
#include <algorithm>
#include <cmath>
#include <format>
#include "../core/Memory.h"
#include "../sdk/Game.h"

MotionBlur::MotionBlur() : Module(0, Category::Category0, XS("Blurs the world when you move or turn")) {
    mode.add(XS("Frame blending"), 0).add(XS("Camera"), 1);
    addEnum(XS("Mode"), XS("Frame blending mixes previous frames in, Camera blurs along the camera movement"), &mode, 1);
    addFloat(XS("Amount"), XS("How long previous frames stay visible"), &amount, 0.15000000596046448f, 0.05000000074505806f, 1.0f, [this] { return mode.selected == 0; });
    addFloat(XS("Intensity"), XS("Length of the blur compared to the camera movement"), &intensity, 1.5f, 0.10000000149011612f, 3.0f, [this] { return mode.selected == 1; });
}

// 0x274460
std::string MotionBlur::getName() {
    return XS("MotionBlur");
}

// 0x2745d0
std::string MotionBlur::getTranslationKey() {
    return XS("mod.motionblur.name");
}

// 0x274760
void MotionBlur::onEnable() {
    history.clear();                                        // under a lock (0xA8) in the DLL
    history.shrink_to_fit();
    if (sdk::backend().resetMotionBlur) sdk::backend().resetMotionBlur();   // 0xd26f0
}

// 0x274760
void MotionBlur::onDisable() {
    history.clear();                                        // under a lock (0xA8) in the DLL
    history.shrink_to_fit();
    if (sdk::backend().resetMotionBlur) sdk::backend().resetMotionBlur();   // 0xd26f0
}

// 0x274870
void MotionBlur::onRenderLevel(void* ctx) {
    if (!sdk::getLocalPlayer()) return;
    lastFrame = sdk::currentTimeMillis();                    // GetTickCount64
    const std::int64_t now = sdk::steadyNanos();
    history.push_back({now, sdk::backend().playerRotation, value});
    while (history.size() > 2 && now - history[1].time >= 16667000) history.pop_front();   // one frame at 60 Hz
    if (lastMode != mode.selected) {
        lastMode = mode.selected;
        if (sdk::backend().resetMotionBlur) sdk::backend().resetMotionBlur();
    }
}
