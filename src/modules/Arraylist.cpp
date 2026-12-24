#include "Arraylist.h"
#include <algorithm>
#include <cmath>
#include <format>
#include "../core/Memory.h"
#include "../sdk/Game.h"
#include <algorithm>
#include <cmath>
#include <cstdint>
#include <format>
#include "../core/ModuleManager.h"
#include "ClickGui.h"

Arraylist::Arraylist() : Module(0, Category::Category0, XS("Display your enabled modules on the HUD!")) {
    addFloat(XS("Color Speed"), XS("Rainbow text speed"), &colorSpeed, 2.0f, 1.0f, 5.0f);
    addFloat(XS("Saturation"), XS("Rainbow text saturation"), &saturation, 0.5f, 0.0f, 1.0f);
    addBool(XS("Background"), XS("Renders a background behind the text"), &background, true);
    addBool(XS("ClickToggle"), XS("Toggle modules in Arraylist by clicking"), &clicktoggle, true);
    addBool(XS("Keybinds"), XS("Shows module keybinds"), &keybinds, true);
    addColor(XS("Color"), XS("Background color"), &color, Color{1.0f, 1.0f, 1.0f, -1.0f}, [this] { return background; });
    addFloat(XS("Opacity"), XS("Background opacity"), &opacity, 0.800000011920929f, 0.0f, 1.0f, [this] { return background; });
}

// 0x4bc3f0
std::string Arraylist::getName() {
    return XS("Arraylist");
}

// 0x4bc550
std::string Arraylist::getTranslationKey() {
    return XS("mod.arraylist.name");
}

// 0x4bc6e0
void Arraylist::onRender14(void* ctx) {
    const sdk::Backend& game = sdk::backend();
    const float right = game.gui.width, k = right / game.guiWidthPixels;
    const float mouseX = game.mouseX * k, mouseY = game.mouseY * k;
    static bool wasDown = game.mouseDown[0];
    const bool down = game.mouseDown[0], clicked = down && !wasDown;
    wasDown = down;
    const std::vector<Row> list = rows();
    listWidth = list.empty() ? 10.0f : list.front().width + 2.0f + 2.0f;
    const auto* gui = dynamic_cast<ClickGui*>(ModuleManager::instance->find("ClickGui"));
    sdk::draw::tint({1, 1, 1, 1});
    sdk::draw::begin(sdk::draw::Triangles);
    float top = 0;
    for (std::size_t i = 0; i < list.size(); ++i) {
        Module& m = *list[i].module;
        const float full = right - ((right - list[i].width) + -2.0f), shown = m.listPosition;
        const double target = m.enabled ? full : -1.0;
        const float aim = static_cast<float>(target);
        const double step = static_cast<double>(std::max(shown, aim) - std::min(shown, aim)) * 0.04;
        m.listPosition = static_cast<float>((shown < target ? step : -step) + shown);
        const float left = right - shown, x = left + -2.0f, bottom = top + 2.0f + 10.0f;
        if (background && opacity > 0) {
            float alpha = opacity;
            if (!sdk::isInGameScreen() && x < mouseX && top < mouseY && mouseY < bottom && mouseX < right && clicktoggle) {
                alpha *= down ? 0.8f : 0.3f;
                if (clicked) m.setState(!m.enabled);
            }
            float corner = 4.2f;
            bool square = false;
            if (i + 1 < list.size()) {                         // the rounding does not go past the next, shorter line
                const float next = list[i + 1].width, over = full - (right - ((right - next) + -2.0f));
                square = next == list[i].width || over == -1.0f;
                if (over <= 4.2f) corner = over;
            }
            if (square) sdk::draw::rect({x, top, right, bottom}, color, alpha);
            else sdk::draw::roundedInBatch({x, top - corner}, {(right - x) + corner, (bottom - top) + corner}, gui ? gui->roundingSmoothness : 0, {color.r, color.g, color.b, alpha}, corner, 0x22);
        }
        sdk::drawText({left + 1.0f + -1.0f, top + 1.0f}, list[i].name, textColor(static_cast<int>(i)), 1.0f, 7, true);
        top += (right - left) / full * 12.0f;
    }
    sdk::draw::end();
    listHeight = top;
}

std::vector<Arraylist::Row> Arraylist::rows() {
    // the enabled modules, and those still sliding off the screen
    const auto* list = dynamic_cast<Arraylist*>(ModuleManager::instance->find("Arraylist"));
    std::vector<Row> out;
    for (const auto& m : ModuleManager::instance->modules) {
        if (!m->vf35() || !m->isVisible()) continue;           // vf35: false for the heads-up display
        if (!m->enabled && m->listPosition == 0 && m->listTarget == 0) continue;
        std::string name = m->getName();
        if (m->getKey() != 0 && list && list->keybinds) name = std::format("{} [{}]", name, sdk::keyName(m->getKey()));
        const float width = sdk::getTextWidth(name, 1.0f, 7);
        out.push_back({m.get(), std::move(name), width});
    }
    std::sort(out.begin(), out.end(), [](const Row& a, const Row& b) { return a.width != b.width ? a.width > b.width : a.name < b.name; });
    return out;
}

Color Arraylist::textColor(int row) const {
    if (saturation == 0) return {1, 1, 1, 1};
    const float period = colorSpeed * 1000.0f;
    const auto now = static_cast<std::uint64_t>(sdk::currentTimeMillis() + row * 100);
    const float h = std::fmod(static_cast<float>(now % static_cast<std::uint32_t>(period)) / period, 1.0f) / 0.16666667f;
    const int side = static_cast<int>(h);
    const float f = h - static_cast<float>(side), low = 1.0f - saturation, down = 1.0f - saturation * f, up = 1.0f - saturation * (1.0f - f);
    switch (side) {
        case 0: return {1, up, low, 1};
        case 1: return {down, 1, low, 1};
        case 2: return {low, 1, up, 1};
        case 3: return {low, down, 1, 1};
        case 4: return {up, low, 1, 1};
        default: return {1, low, down, 1};
    }
}
