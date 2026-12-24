#include "HudModule.h"
#include <algorithm>
#include <cmath>
#include "../sdk/Game.h"

HudModule::HudModule(int k, Category c, const std::string& desc) : Module(k, c, desc) {
    anchor.add(XS("Top left"), 0).add(XS("Top right"), 1).add(XS("Bottom left"), 2).add(XS("Bottom right"), 3);
    addEnum(XS("Anchor"), XS(""), &anchor, 0);
    addBool(XS("Centered horizontally"), XS(""), &centeredHorizontally, false);
    addBool(XS("Centered vertically"), XS(""), &centeredVertically, false);
    removeSetting(XS("Visible"));                // a HUD element does not have this setting
}
bool HudModule::isHudModule() { return true; }
bool HudModule::vf35() { return false; }
void HudModule::loadConfig(const Json& json) {
    Module::loadConfig(json);
    const std::string name = getDisplayName();
    if (!json.contains(name)) return;
    const Json saved = json.at(name);
    if (saved.isNull()) return;
    if (saved.contains(XS("X")) && !saved.at(XS("X")).isNull()) x = saved.at(XS("X")).number<float>();
    if (saved.contains(XS("Y")) && !saved.at(XS("Y")).isNull()) y = saved.at(XS("Y")).number<float>();
}
void HudModule::saveConfig(Json& json) {
    Module::saveConfig(json);
    Json& out = json[getDisplayName()];
    out[XS("X")] = x;
    out[XS("Y")] = y;
}
void HudModule::resetSettings() { Module::resetSettings(); x = y = -1.0f; initPosition(); }
void HudModule::initPosition() {}
void HudModule::render() {}
Vec2 HudModule::getSize() { return {}; }
void HudModule::renderInEditor(bool selected) { render(); if (selected) drawEditorOverlay(); }
void HudModule::drawEditorOverlay() {
    const Vec2 s = getSize();
    if (s.x == 0.0f && s.y == 0.0f) return;
    const Vec2 p = getPosition(x, y);
    sdk::draw::begin(sdk::draw::LineStrip);
    const auto& b = sdk::backend();
    const float k = sdk::getGuiData().width / b.guiWidthPixels;
    const bool hovered = isHovered(b.mouseX * k, b.mouseY * k);
    sdk::draw::color(hovered ? Color{1, 0, 0, 1} : Color{1, 1, 1, 1});
    sdk::draw::vertex(p.x, p.y);
    sdk::draw::vertex(p.x, s.y + p.y + 1.0f);
    sdk::draw::vertex(s.x + p.x + 1.0f, s.y + p.y + 1.0f);
    sdk::draw::vertex(s.x + p.x + 1.0f, p.y);
    sdk::draw::vertex(p.x, p.y);
    sdk::draw::end();
}
void HudModule::drawEditorLabel(const std::string& label, Vec2 elementSize, bool selected) {
    if (!sdk::getLocalPlayer() || !sdk::isHudVisible()) return;
    if (selected) onFrame();
    const Vec2 p = getPosition(x, y);
    sdk::drawText({p.x + elementSize.x * 0.5f - sdk::getTextWidth(label, 1.0f, 7) * 0.5f, p.y + 2.0f}, label, Color{1, 1, 1, 1}, 1.0f, 7, true);
    if (selected) drawEditorOverlay();
}
Vec2 HudModule::labelSize(const std::string& label, Vec2 elementSize) {
    return {std::max(sdk::getTextWidth(label, 1.0f, 7), elementSize.x), std::max(15.0f, elementSize.y)};
}

// Game interface element (boss bar, chat, scoreboard...) made movable. This code is repeated in each module concerned.
void HudModule::VanillaElement::release() {
    found = moved = false;
    control = nullptr;
}
bool HudModule::VanillaElement::acquire(const char* name) {
    const std::string& screen = sdk::screenName();
    if (!sdk::getLocalPlayer() || !sdk::isHudVisible() || screen.ends_with(XS("loading_progress_screen"))) { release(); return false; }
    if (screen != XS("hud_screen")) return false;
    if (!control || (recheck && !sdk::isControlValid(*control))) control = sdk::findControl(name);
    return control != nullptr;
}
void HudModule::followVanilla(VanillaElement e, bool move) {
    if (move != e.wasMoving && e.found) {
        e.wasMoving = move;
        sdk::setControlPosition(*e.control, move ? getPosition(x, y) : e.original);
        e.moved = move;
    }
    if (!(e.moved && e.found)) {
        if (x == -1.0f && y == -1.0f) { x = e.control->position.x; y = e.control->position.y; }
        if (!e.found) {
            e.original = e.control->position;
            e.size = e.control->size;
            if (e.onFound) e.onFound();
            e.found = true;
        }
        if (!e.moved) { e.lastPosition = getPosition(x, y); e.moved = true; }
    }
    const Vec2 p = getPosition(x, y);
    e.size = e.control->size;
    if (move) sdk::setControlPosition(*e.control, p);
}

Vec2 HudModule::getPosition(float px, float py) {
    const sdk::GuiData gui = sdk::getGuiData();
    const Vec2 size = getSize();
    Vec2 p{px, py};
    switch (static_cast<Anchor>(anchor.selected)) {
        case Anchor::TopRight: p.x = gui.width - px - size.x; break;
        case Anchor::BottomLeft: p.y = gui.height - py - size.y; break;
        case Anchor::BottomRight: p = {gui.width - px - size.x, gui.height - py - size.y}; break;
        default: break;
    }
    if (centeredHorizontally) p.y = gui.height * 0.5f - size.y * 0.5f;
    if (centeredVertically) p.x = gui.width * 0.5f - size.x * 0.5f;
    // rounded to the pixel (0x168ef0)
    p.x = static_cast<float>(static_cast<int>(p.x * gui.scale)) * gui.invScale;
    p.y = static_cast<float>(static_cast<int>(p.y * gui.scale)) * gui.invScale;
    return p;
}
bool HudModule::isHovered(float mx, float my) {
    const Vec2 p = getPosition(x, y), s = getSize();
    return mx >= p.x && mx < p.x + s.x && my >= p.y && my < p.y + s.y;
}
// Outside the game screen, the HUD is only visible in the editor (ClickGui open, tab 4).
bool HudModule::shouldRender() {
    if (sdk::isInGameScreen()) return true;
    return sdk::isClickGuiOpen() && sdk::getClickGuiTab() == 4;
}

TextHudModule::TextHudModule(int k, Category c, const std::string& desc) : HudModule(k, c, desc) {
    font.add(XS("Noto Sans"), 0).add(XS("Mojangles"), 1);
    addEnum(XS("Font"), XS(""), &font, 0);
    addBool(XS("Shadow"), XS("Displays a shadow behind the text"), &shadow, true);
    addBool(XS("Rainbow text"), XS(""), &rainbowText, false);
    addColor(XS("Text color"), XS(""), &textColor, Color{0.78431374f, 0.78431374f, 0.78431374f, -1.0f}, [this] { return !rainbowText; });
    modTextType.add(XS("None"), 0).add(XS("Prefix"), 1).add(XS("Suffix"), 2);
    addEnum(XS("Mod text type"), XS("Whether the module should have a prefix, suffix or nothing"), &modTextType, 1);
    addBool(XS("Background"), XS(""), &background, false);
    addColor(XS("Background color"), XS(""), &backgroundColor, Color{0.0f, 0.0f, 0.0f, 0.5f}, [this] { return background; });
    addBool(XS("Outline"), XS(""), &outline, false, [this] { return background; });
    addFloat(XS("Outline size"), XS(""), &outlineSize, 1.0f, 1.0f, 4.0f, [this] { return background && outline; });
    addColor(XS("Outline color"), XS(""), &outlineColor, Color{0.0f, 0.0f, 0.0f, 0.8f}, [this] { return background && outline; });
    addBool(XS("Round corners"), XS(""), &roundCorners, true, [this] { return background; });
    addFloat(XS("Roundness"), XS(""), &roundness, 10.0f, 0.5f, 45.0f, [this] { return background && roundCorners; });
    addFloat(XS("Radius"), XS(""), &radius, 4.2f, 0.1f, 15.0f, [this] { return background && roundCorners; });
    addFloat(XS("Size"), XS(""), &size, 1.0f, 0.5f, 2.0f);
    addBool(XS("Brackets"), XS("Adds brackets around text"), &brackets, true);
}
void TextHudModule::removeSuffix() {
    modTextType.entries.pop_back();
    for (Setting* s : settings) if (s->name == XS("Mod text type")) s->description = XS("Whether the module should have a prefix or nothing");
}
std::string TextHudModule::getText() { return {}; }
Vec2 TextHudModule::getSize() {
    const float pad = background ? radius * size : 0.0f;
    const float w = sdk::getTextWidth(getText(), size, fontId()) + pad;
    return {std::max(w, 5.0f), sdk::getTextHeight(size, fontId()) + pad};
}

Color rainbow() {
    const float hue = static_cast<float>((sdk::currentTimeMillis() + 1) % 3000) / 3000.0f;
    const float h = std::fmod(hue, 1.0f) / 0.16666667f;
    const int i = static_cast<int>(h);
    const float f = h - static_cast<float>(i), down = f * -0.5f + 1.0f, up = (1.0f - f) * -0.5f + 1.0f;
    switch (i) {
        case 0: return {1, up, 0.5f, 1};
        case 1: return {down, 1, 0.5f, 1};
        case 2: return {0.5f, 1, up, 1};
        case 3: return {0.5f, down, 1, 1};
        case 4: return {up, 0.5f, 1, 1};
        default: return {1, 0.5f, down, 1};
    }
}
void TextHudModule::render() {
    const std::string text = getText();
    const Vec2 p = getPosition(x, y), s = getSize();
    const Vec2 at{s.x * 0.5f + p.x - sdk::getTextWidth(text, size, fontId()) * 0.5f,
                  s.y * 0.5f + p.y - sdk::getTextHeight(size, fontId()) * 0.5f};
    if (background) drawBackground();
    Color c = textColor;
    if (rainbowText) c = rainbow();
    sdk::drawText(at, text, c, size, fontId(), shadow);
}
void TextHudModule::drawBackground() {
    const Vec2 p = getPosition(x, y), s = getSize();
    const float smooth = radius * size;
    if (outline) {
        const float t = size * outlineSize;
        if (roundCorners) { sdk::draw::roundedOutline(p, s, roundness, backgroundColor, outlineColor, t, smooth); return; }
        const float r = p.x + s.x, b = p.y + s.y;
        sdk::draw::begin(sdk::draw::Triangles);
        sdk::draw::rect({p.x, p.y, r, p.y + t}, outlineColor, outlineColor.a);
        sdk::draw::rect({p.x, p.y + t, p.x + t, b}, outlineColor, outlineColor.a);
        sdk::draw::rect({r - t, p.y + t, r, b}, outlineColor, outlineColor.a);
        sdk::draw::rect({p.x + t, b - t, r - t, b}, outlineColor, outlineColor.a);
        sdk::draw::rect({p.x + t, p.y + t, r - t, b - t}, backgroundColor, backgroundColor.a);
    } else {
        if (roundCorners) { sdk::draw::rounded(p, s, roundness, backgroundColor, smooth); return; }
        sdk::draw::begin(sdk::draw::Triangles);
        sdk::draw::rect({p.x, p.y, p.x + s.x, p.y + s.y}, backgroundColor, backgroundColor.a);
    }
    sdk::draw::end();
}
// Fades a key color towards its pressed/released state.
void fadeColor(Color& current, const Color& pressed, const Color& released, bool down, bool animate, float speed) {
    const Color& target = down ? pressed : released;
    const auto near = [](float a, float b) { return std::fabs(a - b) < 0.01f; };
    if (!animate || (near(current.r, target.r) && near(current.g, target.g) && near(current.b, target.b) && near(current.a, target.a))) { current = target; return; }
    const float t = sdk::backend().deltaTime * speed;
    current.r += t * (target.r - current.r);
    current.g += t * (target.g - current.g);
    current.b += t * (target.b - current.b);
    current.a += t * (target.a - current.a);
}
