#include "Waila.h"
#include <algorithm>
#include <cmath>
#include <format>
#include "../core/Memory.h"
#include "../sdk/Game.h"
#include "../core/ModuleManager.h"
#include "ClickGui.h"
#include <format>

Waila::Waila() : HudModule(0, Category::Category0, XS("Displays the type of the block or entity you're looking at")) {
    font.add(XS("Noto Sans"), 0).add(XS("Mojangles"), 1);
    addEnum(XS("Font"), XS(""), &font, 0);
    addFloat(XS("Size"), XS(""), &size, 1.0f, 0.5f, 2.0f);
    addBool(XS("Simple names"), XS("Uses simplified names"), &simpleNames, false);
    addBool(XS("Show nametag"), XS("Uses the nametag of an entity instead of its type, if available"), &showNametag, true);
    addColor(XS("Text color"), XS(""), &textColor, Color{1.0f, 1.0f, 1.0f, -1.0f});
    addColor(XS("Background color"), XS(""), &backgroundColor, Color{0.0f, 0.0f, 0.0f, 0.5f});
}

// 0x16fc50
std::string Waila::getName() {
    return XS("Waila");
}

// 0x16fda0
std::string Waila::getTranslationKey() {
    return XS("mod.waila.name");
}

// 0x16ff10
void Waila::initPosition() {
    if (x != -1.0f || y != -1.0f) return;
    x = sdk::getGuiData().width * 0.5f - 15.0f;
    y = 12.0f;
    centeredVertically = true;
}

// 0x16ffe0
void Waila::render() {
    const sdk::Backend& game = sdk::backend();
    const int type = game.hit.type;
    if (!sdk::getLocalPlayer() || type == 3 || (type == 1 && game.target.excluded)) return;
    const std::string text = targetText();
    if (text.empty()) return;
    const int f = fontId();
    float textHeight = sdk::getTextHeight(size, f), textWidth = 0, height = size * 20.0f;
    if (text.find('\n') == std::string::npos) textWidth = sdk::getTextWidth(text, size, f);
    else {
        float rows = 0;
        for (std::size_t from = 0;; ++rows) {
            const std::size_t to = text.find('\n', from);
            textWidth = std::max(textWidth, sdk::getTextWidth(text.substr(from, to - from), size, f));
            if (to == std::string::npos) { ++rows; break; }
            from = to + 1;
        }
        textHeight = (textHeight + 2.0f) * rows * size - (size + size);
        height = size * 4.0f + textHeight;
    }
    const float icon = type == 0 ? size * 19.0f : 0.0f;
    lastSize = {textWidth + size * 4.0f + icon, height};
    const Vec2 at = getPosition(x, y);
    const auto* menu = dynamic_cast<ClickGui*>(ModuleManager::instance->find("ClickGui"));
    sdk::draw::rounded(at, lastSize, menu ? menu->roundingSmoothness : 0.0f, backgroundColor, 4.2f);
    const float middle = height * 0.5f + at.y, left = size * 2.0f + at.x, top = size * -7.5f + middle;
    sdk::drawText({icon + left, middle - textHeight * 0.5f}, text, textColor, size, f, true);
    if (type != 0) return;
    if (game.target.item.name.ends_with(XS("fence_gate"))) {
        sdk::draw::push();
        sdk::draw::isometric(size * 8.0f + left, size * 18.0f + top, size);
        sdk::draw::block(game.target.item);
        sdk::draw::pop();
    } else sdk::draw::stack(game.target.item, {left, top}, 1.0f, size, false);
}

// 0x174bf0
void Waila::renderInEditor(bool selected) {
    if (sdk::getLocalPlayer() && sdk::backend().hit.type != 3) render();   // 3 = nothing targeted
    else {
        const std::string text = simpleNames ? XS("Air") : XS("minecraft:air");
        lastSize = {size * 4.0f + sdk::getTextWidth(text, size, fontId()), size * 20.0f};
        const Vec2 p = getPosition(x, y);
        const float h = sdk::getTextHeight(size, fontId());
        const auto* menu = dynamic_cast<ClickGui*>(ModuleManager::instance->find("ClickGui"));
        sdk::draw::rounded(p, lastSize, menu ? menu->roundingSmoothness : 0.0f, backgroundColor, 4.2f);   // menu setting (0x170)
        sdk::drawText({size + size + p.x, lastSize.y * 0.5f + p.y - h * 0.5f}, text, textColor, size, fontId(), true);
    }
    if (selected) drawEditorOverlay();
}

// 0x175230
Vec2 Waila::getSize() {
    return lastSize;
}

int Waila::fontId() const {
    return font.selected == 1 ? 6 : 7;
}

std::string Waila::targetText() const {
    const sdk::Target& t = sdk::backend().target;
    if (sdk::backend().hit.type == 0) return simpleNames ? sdk::prettyName(t.shortName) : t.name;
    if (sdk::backend().hit.type != 1) return "";
    if (showNametag && !t.nametag.empty()) return t.nametag;
    std::string text = simpleNames ? sdk::prettyName(t.shortName) : t.name;
    if (t.name != XS("minecraft:horse")) return text;
    const auto color = [](const sdk::Attribute& a, float best) {
        const float part = (a.value - a.min) / (best - a.min);
        return part < 0.33f ? "§c" : part < 0.66f ? "§6" : "§a";
    };
    const auto line = [&](const char* key, const char* label, std::optional<float> best) {
        const auto found = t.attributes.find(key);
        if (found == t.attributes.end()) return;
        const sdk::Attribute& a = found->second;
        const float top = best.value_or(a.max);
        text += std::format("\n§r{}: §c{:.2f}§r/{}{:.2f}§r/§a{:.2f}", label, a.min, color(a, top), a.value, top);
    };
    line("minecraft:health", "Health", std::nullopt);
    line("minecraft:horse.jump_strength", "Jump strength", 1.0f);
    line("minecraft:movement", "Speed", 1.0f);
    return text;
}
