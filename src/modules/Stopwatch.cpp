#include "Stopwatch.h"
#include <algorithm>
#include <cmath>
#include <format>
#include "../core/Memory.h"
#include "../sdk/Game.h"

Stopwatch::Stopwatch() : TextHudModule(0, Category::Category0, XS("A simple stopwatch")) {
    addButton(XS("Start"), XS("Starts/resumes the stopwatch"), [this] { start(); }, XS("Start"), [this] { return !running; });
    addButton(XS("Stop"), XS("Stops/pauses the stopwatch"), [this] { stop(); }, XS("Stop"), [this] { return running; });
    addButton(XS("Reset"), XS("Resets the stopwatch"), [this] { reset(); }, XS("Reset"));
    addBool(XS("Stop on event"), XS("Stops when certain events are triggered"), &stopOnEvent, false);
    addBool(XS("Stop on ender dragon"), XS("Stops when the ender dragon is killed"), &stopOnEnderDragon, false, [this] { return stopOnEvent; });
    addBool(XS("Stop on wither"), XS("Stops when the wither is killed"), &stopOnWither, false, [this] { return stopOnEvent; });
    addBool(XS("Show milliseconds"), XS(""), &showMilliseconds, true);
    addKeybind(XS("Start/Stop key"), XS("Key to start/stop the stopwatch"), &startStopKey, 0);
    addKeybind(XS("Reset key"), XS("Key to reset the stopwatch"), &resetKey, 0);
}

// 0x20f3b0
std::string Stopwatch::getName() {
    return XS("Stopwatch");
}

// 0x20f510
std::string Stopwatch::getTranslationKey() {
    return XS("module.stopwatch.name");
}

// 0x20f7e0
void Stopwatch::onTick() {
    if (!stopOnEvent || !running) return;
    for (const sdk::ActorView& a : sdk::backend().actors) {        // 0x7aca20
        if (a.type == 0xB35 && !stopOnEnderDragon) continue;       // dragon
        if (a.type == 0x10B34 && !stopOnWither) continue;          // wither
        if (a.dying && running) stop();
    }
}

// 0x20f6a0
void Stopwatch::onKeyEvent(int k, bool down, bool* cancel) {
    press(k, down, cancel);
}

// 0x20f730
void Stopwatch::onFrame() {
    // leaving a world stops the stopwatch
    if (!sdk::getLocalPlayer() && running) {
        running = false;
        elapsed += sdk::clockMillis() - startedAt;
    }
}

// 0x20f880
void Stopwatch::onMouseEvent(int button, bool down, bool* cancel) {
    press(translateMouseButton(button) - 100, down, cancel);
}

// 0x20f950
void Stopwatch::onControllerEvent(int button, bool down, bool* cancel) {
    press(button - 50, down, cancel);
}

// 0x20f9e0
void Stopwatch::resetSettings() {
    Module::resetSettings();
    x = y = -1.0f;
    initPosition();
    reset();
}

// 0x20fa20
void Stopwatch::initPosition() {
    if (x != -1.0f || y != -1.0f) return;
    anchor.selected = 3;                                   // the DLL finds the "Anchor" setting by name (0x269d70)
    const Vec2 s = getSize();
    x = 100.0f;
    y = s.y;
}

// 0x20fc80
std::string Stopwatch::getText() {
    // No brackets or prefix here, unlike the other texts. Time in milliseconds.
    std::int64_t ms = elapsed;
    if (running) ms += sdk::clockMillis() - startedAt;
    std::string s;
    if (ms > 3599999 || ms < -3599999) s = std::format("{:02d}:", ms / 3600000);
    s += std::format("{:02d}:{:02d}", ms / 60000 % 60, ms / 1000 % 60);
    if (showMilliseconds) s += std::format(".{:03d}", ms % 1000);
    return s;
}

void Stopwatch::start() {
    if (running) return;
    running = true;
    startedAt = sdk::clockMillis();
}

void Stopwatch::stop() {
    if (!running) return;
    running = false;
    elapsed += sdk::clockMillis() - startedAt;
}

void Stopwatch::reset() {
    running = false;
    startedAt = elapsed = 0;
}

void Stopwatch::press(int k, bool down, bool* cancel) {
    if (!down || !sdk::isInGameScreen()) return;
    if (k == startStopKey) { if (running) stop(); else start(); }
    else if (k == resetKey) reset();
    else return;
    *cancel = true;
}
