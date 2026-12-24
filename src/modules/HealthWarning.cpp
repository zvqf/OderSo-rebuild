#include "HealthWarning.h"
#include <algorithm>
#include <cmath>
#include <format>
#include "../core/Memory.h"
#include "../sdk/Game.h"

HealthWarning::HealthWarning() : Module(0, Category::Category0, XS("Shows a colored border when your health goes below a certain value")) {
    addInt(XS("Health"), XS("Health value at which the border will show"), &health, 10, 1, 20);
    addBool(XS("Fade color"), XS("Fades the border relative to your health"), &fadeColor, true);
    addColor(XS("Color"), XS("Color of the border"), &color, Color{1.0f, 0.0f, 0.0f, 0.5f});
    addBool(XS("Show in UI"), XS("Shows the border in Minecraft's UIs (ingame menu, chat, ...)"), &showInUI, false);
}

// 0x2e6e70
std::string HealthWarning::getName() {
    return XS("HealthWarning");
}

// 0x2e6fe0
std::string HealthWarning::getTranslationKey() {
    return XS("mod.health_warning.name");
}

// 0x2e7170
void HealthWarning::onFrame() {
    if (!sdk::getLocalPlayer()) return;
    if (!showInUI && sdk::screenName() != XS("hud_screen")) return;
    if (sdk::backend().creative || sdk::backend().spectator) return;
    const auto& attributes = sdk::backend().attributes;
    const auto hp = attributes.find(XS("minecraft:health"));
    if (hp == attributes.end()) return;
    int total = int(hp->second);
    if (const auto extra = attributes.find(XS("minecraft:absorption")); extra != attributes.end()) total += int(extra->second);
    if (total > health) return;
    const sdk::GuiData gui = sdk::getGuiData();
    const float w = gui.width, h = gui.height, dx = w / 7.0f, dy = h / 7.0f;
    const float edge = fadeColor ? color.a - float(total) / float(health) * color.a : color.a;
    sdk::draw::tint({1, 1, 1, 1});
    sdk::draw::begin(sdk::draw::Triangles);
    // gradient frame: opaque at the edge, transparent inwards. The color is only sent again when it changes (";").
    const auto outer = [&](float vx, float vy, bool set = true) { if (set) sdk::draw::color(color, edge); sdk::draw::vertex(vx, vy); };
    const auto inner = [&](float vx, float vy, bool set = true) { if (set) sdk::draw::color(color, 0.0f); sdk::draw::vertex(vx, vy); };
    outer(0, 0); outer(0, h, false); inner(dx, h - dy);                       // left
    outer(0, 0); inner(dx, h - dy); inner(dx, dy, false);
    outer(0, 0); inner(dx, dy); inner(w - dx, dy, false);                     // top
    outer(0, 0); inner(w - dx, dy); outer(w, 0);
    outer(0, h, false); outer(w, h, false); inner(w - dx, h - dy);            // bottom
    outer(0, h); inner(w - dx, h - dy); inner(dx, h - dy, false);
    outer(w, 0); inner(w - dx, dy); inner(w - dx, h - dy, false);             // right
    outer(w, 0); inner(w - dx, h - dy); outer(w, h);
    sdk::draw::end();
}
