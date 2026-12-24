#include "Notifications.h"
#include <algorithm>
#include <cmath>
#include <format>
#include "../core/Memory.h"
#include "../core/ModuleManager.h"
#include "ClickGui.h"
#include "../sdk/Game.h"

Notifications::Notifications() : Module(0, Category::Category4, XS("Displays additional notifications")) {
    addBool(XS("Shadow"), XS("Displays a shadow behind the text"), &shadow, true);
    addBool(XS("Rainbow text"), XS(""), &rainbowText, false);
    addColor(XS("Text color"), XS(""), &textColor, Color{1.0f, 1.0f, 1.0f, -1.0f}, [this] { return !rainbowText; });
    addColor(XS("Background color"), XS(""), &backgroundColor, Color{0.0f, 0.0f, 0.0f, 0.6000000238418579f});
    addBool(XS("Outline"), XS(""), &outline, false);
    addFloat(XS("Outline size"), XS(""), &outlineSize, 2.0f, 1.0f, 4.0f, [this] { return outline; });
    addColor(XS("Outline color"), XS(""), &outlineColor, Color{0.49803921580314636f, 0.01568627543747425f, 0.7058823704719543f, 1.0f}, [this] { return outline; });
    addColor(XS("Progress color"), XS(""), &progressColor, Color{1.0f, 1.0f, 1.0f, 1.0f});
}

// 0x289550
std::string Notifications::getName() {
    return XS("Notifications");
}

// 0x2896c0
std::string Notifications::getTranslationKey() {
    return XS("mod.notifications.name");
}

void Notifications::push(const std::string& title, const std::string& text, float seconds, bool always) {
    bubbles.push_back({title, text, always, seconds, seconds});
}

void Notifications::Bubble::slide(float seconds, float width) {
    if (offset == -1.0f && !entering) { entering = true; offset = width - width * seconds; }
    else if (entering) offset -= width * seconds;
    else if (leaving) {
        offset += seconds * width;
        if (offset >= width) leaving = alive = false;
        return;
    } else {
        progress = (goal - progress) * -0.65f + goal;
        if (goal == 0.0f && progress < 0.001f) leaving = true;
        return;
    }
    if (offset <= 0.0f) { entering = false; offset = 0; }
}

void Notifications::drawBubbles() {
    std::erase_if(bubbles, [](const Bubble& b) { return !b.alive; });
    if (bubbles.empty()) return;
    const auto g = sdk::getGuiData(); const auto* menu = static_cast<const ClickGui*>(ModuleManager::instance->find(XS("ClickGui")));
    const float edge = g.width + 4.2f; float y = g.height - 30.0f;
    sdk::draw::begin(sdk::draw::Triangles);
    for (Bubble& b : bubbles) {
        if (!enabled && !b.always) continue;
        b.slide(sdk::backend().deltaTime, edge - (g.width - sdk::getTextWidth(b.text, 1, 7) - 6.0f));
        if (!b.since && !b.entering && !b.leaving) b.since = sdk::clockMillis();
        if (b.goal == 1.0f && b.left <= 0.0f && b.left > -1.0f) b.goal = 0;
        else if (b.left > 0.0f && b.progress > 0.9f && !b.entering && !b.leaving) {
            const std::int64_t now = sdk::clockMillis();
            b.left += static_cast<float>(now - b.since) / -1000.0f; b.since = now;
        }
        if (b.left < 0.0f) { b.left = 0; b.leaving = true; }
        const float x = g.width - sdk::getTextWidth(b.text, 1, 7) - 6.0f + b.offset, bottom = y + 24.0f;
        if (!b.alive) continue;
        if (outline) sdk::draw::outlineInBatch({x, y}, {edge - x, bottom - y}, menu->roundingSmoothness, backgroundColor, outlineColor, outlineSize, 4.2f, 10);
        else sdk::draw::roundedInBatch({x, y}, {edge - x, bottom - y}, menu->roundingSmoothness, backgroundColor, 4.2f, 10);
        if (!b.entering && b.left != b.total)
            sdk::draw::rect({x + 4.2f, bottom - 1.0f, (b.total - b.left) * (1.0f / b.total) * (edge - x) + x + 4.2f, bottom}, progressColor, progressColor.a);
        sdk::drawText({x + 4.0f, y + 2.0f}, std::format("§l{}§r\n{}", b.title, b.text), rainbowText ? rainbow() : textColor, 1, 7, shadow);
        y -= 36.0f;
    }
    sdk::draw::end();
}
