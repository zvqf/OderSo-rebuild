#include "Menu.h"
#include <algorithm>
#include <cmath>
#include <cstdlib>
#include <format>
#include "../modules/ClickGui.h"
#include "../modules/CustomCrosshair.h"
#include "../sdk/Game.h"
#include "Config.h"
#include "GlobalSettings.h"
#include "ModuleManager.h"
using namespace sdk;
using draw::Rect;

namespace {
constexpr Color white{1, 1, 1, 1};
constexpr const char* red = "§c";
constexpr int Escape = 0x1B, Backspace = 8, Shift = 0x10, Control = 0x11, Left = 0x25;

float width(const std::string& s, float size = 1) { return getTextWidth(s, size, 7); }
float height(float size = 1) { return getTextHeight(size, 7); }
void write(Vec2 at, const std::string& s, float size, bool shadow = false) { drawText(at, s, white, size, 7, shadow); }
std::string lower(std::string s) { for (char& c : s) c = static_cast<char>(std::tolower(static_cast<unsigned char>(c))); return s; }
Color withAlpha(Color c, float a) { c.a = a; return c; }
Color scaled(Color c, float k) {                   // a component leaving 0..1 starts again from the other end
    const auto wrap = [](float v) { return v > 1.0f ? v - std::floor(v) : v < 0.0f ? -(v - std::ceil(v)) : v; };
    return {wrap(c.r * k), wrap(c.g * k), wrap(c.b * k), c.a};
}
bool elapsed(std::int64_t since, std::int64_t now, std::int64_t wait) { return now - since >= wait; }

struct Hsv { float h, s, v; };
Hsv toHsv(const Color& c) {
    float r = c.r, g = c.g, b = c.b, k = 0;
    if (g < b) { std::swap(g, b); k = -1.0f; }
    if (r < g) { std::swap(r, g); k = -0.33333334f - k; }
    const float chroma = r - std::min(g, b);
    return {std::fabs(k + (g - b) / (chroma * 6.0f + 1e-20f)), chroma / (r + 1e-20f), r};
}
Color fromHsv(float h, float s, float v) {
    if (s == 0.0f) return {v, v, v, 1};
    const float x = std::fmod(h, 1.0f) / 0.16666667f, f = x - static_cast<float>(static_cast<int>(x));
    const float p = (1.0f - s) * v, q = (1.0f - s * f) * v, t = (1.0f - s * (1.0f - f)) * v;
    switch (static_cast<int>(x)) {
        case 0: return {v, t, p, 1};
        case 1: return {q, v, p, 1};
        case 2: return {p, v, t, 1};
        case 3: return {p, q, v, 1};
        case 4: return {t, p, v, 1};
        default: return {v, p, q, 1};
    }
}
// Gradient rectangles, two triangles between begin and end.
void gradient(const Rect& r, const Color& topLeft, const Color& topRight, const Color& bottomLeft, const Color& bottomRight) {   // 0xcce20
    draw::color(bottomLeft); draw::vertex(r.x0, r.y1);
    draw::color(bottomRight); draw::vertex(r.x1, r.y1);
    draw::color(topRight); draw::vertex(r.x1, r.y0); draw::vertex(r.x1, r.y0);
    draw::color(topLeft); draw::vertex(r.x0, r.y0);
    draw::color(bottomLeft); draw::vertex(r.x0, r.y1);
}
void vertical(const Rect& r, const Color& top, const Color& bottom) {   // 0xccc60
    draw::color(bottom); draw::vertex(r.x0, r.y1); draw::vertex(r.x1, r.y1);
    draw::color(top); draw::vertex(r.x1, r.y0); draw::vertex(r.x1, r.y0); draw::vertex(r.x0, r.y0);
    draw::color(bottom); draw::vertex(r.x0, r.y1);
}
void horizontal(const Rect& r, const Color& left, const Color& right) {   // 0xccd40
    draw::color(left); draw::vertex(r.x0, r.y1);
    draw::color(right); draw::vertex(r.x1, r.y1); draw::vertex(r.x1, r.y0); draw::vertex(r.x1, r.y0);
    draw::color(left); draw::vertex(r.x0, r.y0); draw::vertex(r.x0, r.y1);
}
bool& unfolded(Setting& s) { if (!std::holds_alternative<bool>(s.min)) s.min = false; return std::get<bool>(s.min); }   // open choice list
Vec2 pointer() {                                   // division first, like the original: pixel rounding depends on it
    const auto& b = backend(); const GuiData g = getGuiData();
    return {static_cast<float>(b.mouseX) / b.guiWidthPixels * g.width, static_cast<float>(b.mouseY) / (g.height * g.scale) * g.height};
}
void message(std::string_view text) { log(std::vformat(text, std::make_format_args(red))); }
}

Menu& Menu::instance() { static Menu m; return m; }

bool Menu::over(const Rect& r) const { return r.x0 < mouse.x && r.y0 < mouse.y && mouse.x < r.x1 && mouse.y < r.y1; }
bool Menu::take(int b) { return std::exchange(clicked[b], false); }
void Menu::outline(const Rect& r, const Color& fill, const Color& line, float radius, int parts) {
    draw::outlineInBatch({r.x0, r.y0}, {r.x1 - r.x0, r.y1 - r.y0}, gui->roundingSmoothness, fill, line, gui->roundingOutlineSize, radius, parts);
}
// Button with centered text; true when it was just clicked.
bool Menu::textButton(const Rect& r, const std::string& text, bool, float dim) {
    const bool hot = over(r);
    outline(r, dim == 1 ? (hot ? plain.hover : plain.fill) : scaled(white, hot ? 0.75f : 0.5f), plain.line, gui->roundnessRadius);
    if (hot && take()) return true;                // the click frame stops here: the caller leaves without drawing the rest
    write({(r.x1 - r.x0) * 0.5f + r.x0 - width(text) * 0.5f, (r.y1 - r.y0) * 0.5f + r.y0 - height() * 0.5f}, text, 1);
    return false;
}

void Menu::colors() {
    const ClickGui& g = *gui;
    const auto paint = [&](bool own, Color fill, Color line, float hover) {
        return own ? Paint{fill, withAlpha(fill, hover), line} : Paint{g.accentColor, withAlpha(g.accentColor, g.accentHoverOpacity), g.accentOutlineColor};
    };
    accent = paint(false, {}, {}, 0);
    card = paint(g.overrideAccent, g.moduleColor, g.moduleOutlineColor, g.moduleHoverOpacity);
    config = paint(g.overrideAccent2, g.configColor, g.configOutlineColor, g.configHoverOpacity);
    panel = paint(g.overrideAccent3, g.settingsBGColor, g.settingsBGOutlineColor, g.accentHoverOpacity);
    plain = paint(g.overrideAccent4, g.buttonColor, g.buttonOutlineColor, g.buttonHoverOpacity);
    const auto pair = [&](const Color& c) { return Switch{c, scaled(c, g.hoverBrightness)}; };
    on = pair(g.enabledButtonCol); off = pair(g.disabledButtonCol); blocked = pair(g.blockedButtonCol);
}

void Menu::show(Tab next) { if (next == Modules) listReady = false; previous = tab; tab = next; }

void Menu::backdrop() {                            // radial gradient: four triangles around the center of the screen
    const auto g = getGuiData(); const Color dark = withAlpha(gui->darkBackdropColor, gui->progress1), light = withAlpha(gui->lightBackdropColor, gui->progress0);
    const Vec2 corner[] = {{0, 0}, {0, g.height}, {g.width, g.height}, {g.width, 0}};
    draw::begin(draw::TriangleStrip);
    for (int i = 0; i < 4; ++i) {
        const Vec2 a = corner[i], b = corner[(i + 1) % 4];
        draw::color(dark); draw::vertex(a.x, a.y); draw::vertex(b.x, b.y);
        draw::color(light); draw::vertex(g.width * 0.5f, g.height * 0.5f);
    }
    draw::end();
}

void Menu::draw() {
    auto& b = backend();
    gui = static_cast<ClickGui*>(ModuleManager::instance->find(XS("ClickGui")));
    b.clickGuiOpen = true; b.clickGuiTab = tab;
    const GuiData g = getGuiData();
    winW = g.width * gui->guiWidth; winH = g.height * gui->guiHeight;
    winX = g.width * 0.5f - winW * 0.5f; winY = g.height * 0.5f - winH * 0.5f;
    secX = winW * gui->moduleSectLeft + winX; secY = winH * gui->moduleSectTop + winY;
    secW = winW - winW * gui->moduleSectLeft; secH = winH - winH * gui->moduleSectTop;
    const float k = g.width / b.guiWidthPixels;
    mouse = {static_cast<float>(b.mouseX) * k, static_cast<float>(b.mouseY) * k};
    if (tab != ModuleSettings && tab != ClientSettings) waitingKey = false;
    else if (waitingKey) mouse = {0, 0};
    colors();

    if (tab == HudEditor) { hudEditor(); return; }

    const auto advance = [&](float& v, float target, float speed) {
        if (v < target) v += speed / static_cast<float>(b.fps);
        if (v > target || !gui->openAnimation) v = target;
    };
    advance(gui->progress1, gui->darkBackdropColor.a, 0.5f);
    advance(gui->progress0, gui->lightBackdropColor.a, 0.5f);
    advance(gui->progress2, 1.0f, 6.0f);

    draw::tint(white);
    backdrop();
    draw::push();
    const float zoom = gui->progress2;
    if (zoom != 1.0f) {
        const Vec2 c{g.width * 0.5f, g.height * 0.5f};
        draw::scale(zoom, zoom, 1); draw::translate((c.x - c.x * zoom) / zoom, (c.y - c.y * zoom) / zoom, 0);
    }
    const Rect window{winX, winY, winX + winW, winY + winH};
    bool plainBackground = true;
    if (gui->customBackground && !gui->useGIF && fileExists(XS("background.png"))) {
        draw::imageFile(XS("background.png"), {winX, winY}, {winW, winH}, white, gui->backgroundOpacity); plainBackground = false;
    } else if (gui->customBackground && gui->useGIF && fileExists(XS("background.gif"))) {
        if (const std::string frame = b.gifFrame ? b.gifFrame(XS("..\\background.gif")) : ""; !frame.empty()) {
            draw::begin(draw::Quads); draw::colorRGBA(1, 1, 1, gui->backgroundOpacity);
            draw::vertexUV(window.x0, window.y0, 0, 0, 0); draw::vertexUV(window.x0, window.y1, 0, 0, 1); draw::vertexUV(window.x1, window.y1, 0, 1, 1); draw::vertexUV(window.x1, window.y0, 0, 1, 0);
            draw::endTextured(frame); plainBackground = false;
        }
    }
    if (plainBackground) {
        draw::begin(draw::Triangles);
        outline({winX - 1, winY - 1, winX + winW, winY + winH}, gui->bgColor, gui->bgOutlineColor, gui->roundingRadius);
        draw::end();
    }

    // cross, logo, line under the header
    draw::begin(draw::Triangles);
    const float band = secY - winY, top = band * 0.1f + winY, size = secY - band * 0.1f - top;
    const float right = winX + winW - band * 0.1f - 1;
    const Rect cross{right - size, top, right, top + size};
    const bool onCross = over(cross);
    outline(cross, onCross ? plain.hover : plain.fill, plain.line, gui->roundnessRadius);
    if (onCross && take()) { bool cancel = false; key(Escape, true, cancel); }
    draw::end();
    draw::image(XS("mario/cross"), {cross.x0 + 7.5f, cross.y0 + 7.5f}, {size - 15, size - 15});
    draw::image(XS("mario/logo"), {winX + 5, winY + 3}, {size, size});
    draw::tint(white);
    draw::begin(draw::Triangles);
    draw::line({winX, secY}, {winX + winW, secY}, 0.5f, gui->bgOutlineColor);
    tabButton(0, XS("Modules")); tabButton(1, XS("Config Manager")); tabButton(2, XS("Mod Menu Settings")); tabButton(3, XS("Client Settings")); tabButton(4, XS("HUD Editor"));
    folderButton();
    layout();

    const float t = gui->roundingOutlineSize;
    draw::clip({winX - 1 + t, winY - 1 + t}, {winW + 1 - t, winH + 1 - t});
    switch (tab) {
        case Modules: grid(); break;
        case Configs: configs(); break;
        case ModuleSettings: draw::end(); if (selected) settings(selected->settings, selected->getDisplayName() + XS(" module settings")); break;
        case ClientSettings: draw::end(); settings(globals().settings, XS("Client settings")); break;
        case ColorPicker: colorPicker(); break;
        case CrosshairEditor: crosshairEditor(); break;
        default: break;
    }
    draw::end(); draw::flush(); draw::unclip();
    if (tab != Modules) { searching = false; if (!gui->keepSearchText) search.clear(); }

    if ((tab == ModuleSettings || tab == ColorPicker) && selected && selected->isHudModule()) {   // preview at the bottom right
        auto& h = static_cast<HudModule&>(*selected); const Vec2 s = h.getSize(), p = h.getPosition(h.x, h.y);
        draw::push(); draw::translate(snap(g.width - s.x - 2) - p.x, snap(g.height - s.y - 2) - p.y, 0);
        h.renderInEditor(false); draw::flush(); draw::pop();
    }
    draw::begin(draw::Triangles); showTooltip(); draw::end();
    clicked[0] = clicked[1] = false;
    draw::flush(); draw::pop();
}

void Menu::tabButton(int i, const std::string& text) {
    const float y = static_cast<float>(i) * 22.5f + secY + gui->padding; const Rect r{winX + 2.5f, y, secX - 2.5f, y + 20};
    const bool hot = over(r), current = tab == i && (i != ModuleSettings || selected == gui);
    outline(r, hot ? plain.hover : current ? withAlpha(plain.fill, plain.hover.a - 0.05f) : plain.fill, plain.line, gui->roundnessRadius);
    if (hot && take()) {
        if (i == Modules) listReady = false;
        if (i == ModuleSettings) selected = gui;
        previous = tab; tab = static_cast<Tab>(i); gridScroll = 0;
        if (openList) openList->min = false;
        openList = nullptr; listTop = -1;
    }
    draw::fittedText({(r.x1 - r.x0) * 0.5f + r.x0, (r.y1 - r.y0) * 0.5f + r.y0}, text, white, r.x1 - r.x0 - gui->roundingOutlineSize * 2 - 4, 1);
}

void Menu::folderButton() {
    const Rect r{winX + 5, winY + winH - 20, secX - 5, winY + winH - 5};
    const bool copy = isKeyboardDown(Shift), hot = over(r); const std::string text = copy ? XS("Copy Client Path") : XS("Open Client Folder");
    const float line = height(0.75f), icon = line + 3, room = r.x1 - r.x0 - gui->roundingOutlineSize * 2 - 4 - icon - 2;
    outline(r, hot ? plain.hover : plain.fill, plain.line, gui->roundnessRadius);
    if (hot) {
        if (gui->showTooltips) tooltip = copy ? XS("Paste this into File Explorer or hit Win+R, paste, and enter") : XS("Opens the client's folder in the Windows Explorer");
        if (take()) {
            if (copy) setClipboard(XS("%localappdata%/OderSoClient"));
            else if (!backend().openFolder || !backend().openFolder(backend().dataFolder)) {
                message("{}Could not open client folder in Windows Explorer! Path has been copied to your clipboard instead");
                setClipboard(XS("%localappdata%/OderSoClient"));
            }
        }
    }
    const Vec2 c{(r.x1 - r.x0) * 0.5f + r.x0 + (icon + 2) * 0.5f, (r.y1 - r.y0) * 0.5f + r.y0};
    const float x = c.x - std::min(width(text, 0.75f), room) * 0.5f - (icon + 2), y = c.y - line * 0.5f;
    draw::rect({x, y - 1, x + 4, y}, {0.78431374f, 0.7058824f, 0.19607843f, 1}, 1);
    draw::rect({x, y, x + icon, y + 0.5f}, {0.78431374f, 0.6666667f, 0.19607843f, 1}, 1);
    draw::rect({x, y + 0.5f, x + icon, y + line + 0.75f}, {1, 0.88235295f, 0.3529412f, 1}, 1);
    draw::fittedText(c, text, white, room, 0.75f);
}

// ---- Modules tab ---------------------------------------------------------------------------------------------
void Menu::sort() {
    list.clear();
    for (const auto& m : ModuleManager::instance->modules) {
        const auto names = m->getAliases();
        if (lower(m->getDisplayName()).find(search) != std::string::npos || std::any_of(names.begin(), names.end(), [&](const std::string& n) { return n.find(search) != std::string::npos; })) list.push_back(m.get());
    }
    std::sort(list.begin(), list.end(), [this](Module* a, Module* b) {
        if (a->favorite != b->favorite) return a->favorite;
        if (gui->enabledModulesOnTop && a->enabled != b->enabled) return a->enabled;
        return a->getDisplayName() < b->getDisplayName();
    });
}

// Card positions, scrolling and list: done every frame, whatever the tab.
void Menu::layout() {
    const float cols = static_cast<float>(gui->modulesPerRow), rows = static_cast<float>(gui->modulesPerCol), pad = gui->padding;
    cell = {(secW - (cols + 1) * pad) / cols, (secH - (rows + 1) * pad) / rows};
    gridScroll += static_cast<float>(pendingWheel) * 15; pendingWheel = 0;
    int count = 0;
    for (const auto& m : ModuleManager::instance->modules) count += search.empty() || lower(m->getDisplayName()).find(search) != std::string::npos;
    if (gui->modulesPerCol * gui->modulesPerRow <= count) { gridExtra = (static_cast<float>(count) / cols - rows + 1) * (pad + cell.y); gridScroll = std::min(std::max(0.0f, gridScroll), gridExtra + 1); }
    else { gridExtra = -1; gridScroll = 0; }
    if (tab != ModuleSettings && tab != ClientSettings) settingScroll = 0;
    if (!listReady) { listReady = true; sort(); }
}

void Menu::grid() {
    const float pad = gui->padding, w = cell.x, h = cell.y; const int cols = gui->modulesPerRow;
    searchBar();
    if (clicked[0]) searching = false;
    if (gridExtra >= 0) scrollbar(gridExtra);
    for (std::size_t i = 0; i < list.size(); ++i) {
        const int col = static_cast<int>(i) % cols, row = static_cast<int>(i) / cols;
        const float x = static_cast<float>(col) * (w + pad) + pad + secX, y = static_cast<float>(row) * (h + pad) + pad + secY - gridScroll;
        if (y + 4.2f < winY + winH && secY < y + h - 4.2f) moduleCard(*list[i], {x, y, x + w, y + h});
    }
}

void Menu::searchBar() {
    if (!caretTime) caretTime = clockMillis();
    if (elapsed(caretTime, clockMillis(), 500)) { caretTime = clockMillis(); caret = !caret; }
    const float band = secY - winY; const Rect r{secW * 0.25f + secX, band * 0.3f + winY, winX + winW - secW * 0.25f, secY - band * 0.3f};
    const bool hot = over(r); if (hot && take()) searching = true;
    outline(r, hot ? accent.hover : accent.fill, accent.line, 2);
    const float t = gui->roundingOutlineSize, icon = r.y1 - r.y0 - t * 2 - 4, x = r.x0 + t + 3;
    draw::image(XS("mario/magnifying_glass"), {x, r.y0 + t + 2}, {icon, icon});
    const Vec2 at{x + icon + 2, r.y1 - (r.y1 - r.y0) * 0.5f - height(0.85f) * 0.5f};
    write(at, search, 0.85f, true);
    if (searching && caret) write({at.x + width(search, 0.85f) + 2, at.y}, XS("_"), 0.85f, true);
}

void Menu::scrollbar(float max) {
    const float track = winY + winH - gui->roundingRadius - secY, length = secH / (max + secH) * track;
    const float y = (track - length) * (gridScroll / max) + secY + 2; const Rect r{winX + winW - 3, y, winX + winW - 1, y + length - 2};
    const bool hot = over(r);
    draw::roundedInBatch({r.x0, r.y0}, {r.x1 - r.x0, r.y1 - r.y0}, gui->roundingSmoothness, hot ? accent.hover : accent.fill, 1);
    if (!held[0]) { barDrag = false; barY = -1; }
    if (hot && take()) { barY = mouse.y; barDrag = true; return; }
    if (!barDrag) return;
    gridScroll = std::max(0.0f, std::min((secH + max) / track * (mouse.y - barY) + gridScroll, max));
    barY = mouse.y;
}

void Menu::moduleCard(Module& m, Rect full) {
    const float t = gui->roundingOutlineSize, bottom = winY + winH; Rect r = full; int parts = 15;
    if (bottom - t <= r.y1) { r.y1 = bottom + gui->cornerRadius; parts = 0x8C; }   // cut card: without the hidden edge
    if (r.y0 < secY) { r.y0 = secY - gui->cornerRadius; parts = 0x43; }
    const bool hot = over(full) && over({winX, secY, winX + winW, bottom});
    outline(r, hot ? card.hover : card.fill, card.line, gui->cornerRadius, parts);
    if (hot && gui->showTooltips) tooltip = m.description;

    const float middle = (full.x1 - full.x0) * 0.5f + full.x0, radius = 4.2f;
    const Rect toggle{middle - 12.5f, full.y1 - 15, middle + 12.5f, full.y1 - 5}, star{full.x1 - 12.5f, full.y0 + 2.5f, full.x1 - 2.5f, full.y0 + 12.5f};
    const bool onToggle = over(toggle), onStar = over(star);
    if (hot && !onToggle && !onStar && take()) { previous = tab; tab = ModuleSettings; selected = &m; }

    if (secY < toggle.y1 - radius && toggle.y0 + radius < secY + secH) {
        Rect s = toggle; int round = 15;
        if (bottom <= s.y1) { s.y1 = bottom + radius; round = 0x4C; }
        if (s.y0 < secY) { s.y0 = secY - radius; round = 0x23; }
        const Switch& c = m.isBlockedHere() ? blocked : m.enabled ? on : off;
        draw::roundedInBatch({s.x0, s.y0}, {s.x1 - s.x0, s.y1 - s.y0}, gui->roundingSmoothness, onToggle ? c.hover : c.normal, radius, round);
        if (onToggle && take()) { m.setState(!m.enabled); if (gui->enabledModulesOnTop) listReady = false; }
    }
    if (secY < star.y0 && star.y1 < secY + secH) {
        draw::image(onStar ? (m.favorite ? XS("mario/star_hov_fav") : XS("mario/star_hov_unfav")) : m.favorite ? XS("mario/star_fav") : XS("mario/star"), {star.x0, star.y0}, {10, 10});
        if (onStar && take()) { m.favorite = !m.favorite; listReady = false; }
    }
    const std::string name = m.getDisplayName(); const float y = full.y0 + 15;
    if (secY <= y && y + height() <= bottom) draw::textAt({middle, y}, name, white, std::min(1.0f, (full.x1 - full.x0 - t * 2 - 4) / width(name)), 1, false, true, false);
}

// ---- Settings of a module or of the client --------------------------------------------------------------------
void Menu::settings(const std::vector<Setting*>& all, const std::string& title) {
    draw::begin(draw::Triangles);
    const Rect back{secX + 5, secY + 2.5f, secX + 25, secY + 17.5f}; const bool hot = over(back);
    outline(back, hot ? plain.hover : plain.fill, plain.line, gui->roundnessRadius);
    if (hot && take()) {
        listReady = false; previous = tab; tab = Modules; selected = nullptr;
        if (openList) openList->min = false;
        openList = nullptr; listTop = -1;
        return;
    }
    const Vec2 c{(back.x1 - back.x0) * 0.5f + back.x0, (back.y1 - back.y0) * 0.5f + back.y0};
    draw::color(white); draw::vertex(c.x - 4, c.y); draw::vertex(c.x - 1, c.y + 2.5f); draw::vertex(c.x - 1, c.y - 2.5f);   // arrow
    draw::rect({c.x - 1, c.y - 1, c.x + 4, c.y + 1}, white, 1);
    write({back.x1 + 5, c.y - height() * 0.5f}, title, 1);

    const Rect box{secX + 5, secY + 20, winX + winW - 5, winY + winH - 5};
    outline(box, panel.fill, panel.line, gui->cornerRounding);
    std::vector<Setting*> shown; for (Setting* s : all) if (!s->shownWhen || s->shownWhen()) shown.push_back(s);
    const int n = static_cast<int>(shown.size()), rows = static_cast<int>((box.y1 - box.y0) / 10.1f - 1);
    if (rows < n) {
        if (n < settingScroll + rows) settingScroll = n - rows;
        const float h = box.y1 - box.y0 - 5;
        outline({box.x1 - 3.5f, box.y0 + 2.5f, box.x1 - 1.5f, box.y0 + 2.5f + h}, gui->bgColor, gui->bgOutlineColor, 1);
        const float y = h * static_cast<float>(settingScroll) / static_cast<float>(n) + box.y0 + 2.5f;
        outline({box.x1 - 3.5f, y, box.x1 - 1.5f, y + h * static_cast<float>(rows) / static_cast<float>(n)}, accent.fill, accent.line, 1);
    } else settingScroll = 0;
    draw::end();

    draw::clip({winX - 1, winY}, {winW + 1 - gui->roundingOutlineSize, winH - 5});
    float y = secY + 21.5f;
    for (int i = settingScroll; i < n && i <= settingScroll + rows; ++i) {
        Setting& s = *shown[i];
        if (s.shownWhen && !s.shownWhen()) continue;      // a line above may just have hidden it
        draw::begin(draw::Triangles);
        settingRow(s, y, secX + 7);
        draw::end(); draw::flush();
        if (s.type != SettingType::String) y += 10.1f;
    }
    draw::unclip();
    dropDown();
}

void Menu::label(const Setting& s, const std::string& text, float x, float y, float room) {
    const float full = width(text, 0.9f), size = std::min(0.9f, room / full * 0.9f);
    draw::textAt({x, y + height(0.9f) * 0.5f}, text, white, size, 1, false, false, true);
    if (s.isNew && gui->displayNew) draw::textAt({x + full + 2, y + height(0.8f) * 0.5f}, XS("NEW"), {1, 0, 0, 1}, size / 0.9f * 0.8f, 1, false, false, true);
}

void Menu::settingRow(Setting& s, float top, float x) {
    const float right = winX + winW - 5, y = top + 1; const bool free = !openList;
    const bool onRow = secX < mouse.x && mouse.x < right && top < mouse.y && mouse.y < top + 10.1f;
    switch (s.type) {
        case SettingType::Float: case SettingType::Int: number(s, top, x); break;
        case SettingType::Color: {
            Color& v = *static_cast<Color*>(s.value); const Rect r{right - 13.1f, top + 2, right - 6, top + 9.1f}; const bool hot = free && over(r);
            label(s, s.name, x, y, r.x0 - x);
            draw::rect({r.x0 - 0.5f, r.y0 - 0.5f, r.x1 + 0.5f, r.y0 + 0.5f}, white, 1); draw::rect({r.x0 - 0.5f, r.y0, r.x0 + 0.5f, r.y1}, white, 1);
            draw::rect({r.x1 - 0.5f, r.y0, r.x1 + 0.5f, r.y1}, white, 1); draw::rect({r.x0 - 0.5f, r.y1 - 0.5f, r.x1 + 0.5f, r.y1 + 0.5f}, white, 1);
            draw::rect(r, v, hot ? 1 : 0.8f);
            if (hot && take()) { previous = tab; tab = ColorPicker; edited = &v; savedColor = v; }
            if (hot && take(2)) s.reset();
            s.clamp();
            break;
        }
        case SettingType::Bool: {
            bool& v = *static_cast<bool*>(s.value);
            if (free && over({x + 2, y + 1, right - 5, y + 7.1f})) { if (take()) v = !v; if (take(2)) s.reset(); }
            const Rect r{right - 5 - 16.2f, y, right - 5, y + 8.1f};
            draw::roundedInBatch({r.x0, r.y0}, {16.2f, 8.1f}, gui->roundingSmoothness, v ? withAlpha(scaled(withAlpha(accent.fill, 1), 0.8f), 1) : Color{0.5f, 0.5f, 0.5f, 0.5f}, 4.05f);
            draw::circle({v ? r.x1 - 4.455f : r.x0 + 4.455f, r.y0 + 4.05f}, {3.645f, 3.645f}, {1, 1, 1, 0.9f}, gui->roundingSmoothness);
            label(s, s.name, x, y, right - 21.2f - x);
            break;
        }
        case SettingType::Enum: {
            const Rect r{right - secW * 0.3f, y, right - 5, y + 8.1f}; const bool hot = (free || openList == &s) && over(r);
            bool& isOpen = unfolded(s); const bool open = isOpen;
            if (hot && take()) {
                listTop = -1;
                if (!isOpen) { openList = &s; listTop = r.y1; } else openList = nullptr;
                isOpen = !isOpen;
            }
            if (hot && take(2)) s.reset();
            // when open, the box joins the list: its bottom corners disappear underneath
            draw::roundedInBatch({r.x0, r.y0}, {r.x1 - r.x0, open ? 8.1f + 2.835f : 8.1f}, gui->roundingSmoothness, hot ? Color{0.1f, 0.1f, 0.1f, 0.5f} : Color{0, 0, 0, 0.5f}, 2.835f, open ? 0x4C : 15);
            label(s, s.name + ":", x, y, r.x0 - x);
            write({r.x0 + 2.5f, y + 3.24f - height(0.75f) * 0.5f}, s.options->current().name, 0.75f);
            const float tip = right - 10, high = y + 2.673f, low = y + 5.346f;
            draw::line({tip - 2.5f, high}, {tip, low}, 0.25f, white); draw::line({tip + 2.5f, high}, {tip, low}, 0.25f, white);
            break;
        }
        case SettingType::Keybind: {
            int& v = *static_cast<int*>(s.value); const Rect r{right - secW / 3, y, right - 5, y + 8.1f}; const bool hot = free && over(r);
            label(s, s.name, x, y, r.x0 - x);
            draw::roundedInBatch({r.x0, r.y0}, {r.x1 - r.x0, 8.1f}, gui->roundingSmoothness, hot ? accent.hover : accent.fill, 2.835f);
            if (!hot) { if (clicked[0]) waitingKey = false; }
            else {
                if (clicked[0] && !waitingKey) { take(); waitingKey = true; keySetting = &s; }
                if (take(1)) { if (s.value == &gui->key) message("{}You can't unbind the key to open the mod menu!"); else v = 0; }
            }
            const std::string text = waitingKey && keySetting == &s ? std::string(XS("...")) : v == 0 ? std::string(XS("Unbound")) : keyName(v);
            write({(r.x1 - r.x0) * 0.5f + r.x0 - width(text, 0.75f) * 0.5f, y + 3.24f - height(0.75f) * 0.5f}, text, 0.75f);
            break;
        }
        case SettingType::Button: {
            const Rect r{right - secW / 3, y, right - 5, y + 8.1f}; const bool hot = free && over(r);
            label(s, s.name, x, y, r.x0 - x);
            draw::roundedInBatch({r.x0, r.y0}, {r.x1 - r.x0, 8.1f}, gui->roundingSmoothness, hot ? accent.hover : accent.fill, 2.835f);
            const std::string text = std::get<std::string>(s.min);
            if (hot) { if (take()) std::get<std::function<void()>>(s.defaultValue)(); } else if (clicked[0]) waitingKey = false;
            write({(r.x1 - r.x0) * 0.5f + r.x0 - width(text, 0.75f) * 0.5f, y + 3.24f - height(0.75f) * 0.5f}, text, 0.75f);
            break;
        }
        default: break;
    }
    if (onRow && s.type != SettingType::Keybind && s.type != SettingType::Button && gui->showTooltips && !openList && !s.description.empty()) tooltip = s.description;
}

void Menu::number(Setting& s, float top, float x) {
    const bool whole = s.type == SettingType::Int; float* f = whole ? nullptr : static_cast<float*>(s.value); int* i = whole ? static_cast<int*>(s.value) : nullptr;
    const float lo = whole ? static_cast<float>(std::get<int>(s.min)) : std::get<float>(s.min), hi = whole ? static_cast<float>(std::get<int>(s.max)) : std::get<float>(s.max);
    const float right = winX + winW - 10, left = secW / 3 + secX + 7, wide = right - left, r = 3.05f;
    const bool hot = !openList && left - r < mouse.x && mouse.x < right + r * 2 && top + 1 < mouse.y && mouse.y < top + 7.1f;
    const float value = whole ? static_cast<float>(*i) : *f, alpha = hot || s.dragging ? 1.0f : 0.8f;
    float at = std::min(std::max(0.0f, value - lo), hi - lo) / (hi - lo) * wide; const float knob = left + at;
    const std::string text = whole ? std::format("{}", *i) : std::format("{:.2f}", *f); const float shown = width(text, 0.75f);
    label(s, s.name, x, top + 1, left - shown - 5 - x);
    write({left - shown - 5, top + 2.5f}, text, 0.75f);
    draw::rect({left, top + 4.5f, knob + r, top + 6.6f}, scaled(accent.fill, 0.8f), alpha);
    draw::rect({knob, top + 4.5f, right, top + 6.6f}, {0.5f, 0.5f, 0.5f, 1}, alpha);
    draw::circle({knob, top + 5.55f}, {r, r}, white, gui->roundingSmoothness);
    // the value follows the mouse one frame after drawing
    if (s.dragging) { if (held[0] && !held[1]) at = mouse.x - left; else s.dragging = false; }
    else if (hot && take()) s.dragging = true;
    const float v = (hi - lo) * (at / wide) + lo;
    if (whole) { *i = static_cast<int>(std::round(v)); const bool any = std::exchange(s.noMaximum, false); s.clamp(); s.noMaximum = any; }
    else { *f = v; s.clamp(); }
    if (hot && take(2)) s.reset();
}

void Menu::dropDown() {                            // on top of the other settings
    if (!openList || listTop == -1) return;
    draw::begin(draw::Triangles);
    const float x0 = winX + winW - 5 - secW * 0.3f, x1 = winX + winW - 10; float y = listTop; EnumSetting& o = *openList->options; bool chose = false;
    for (std::size_t i = 0; i < o.entries.size(); ++i) {
        if (!o.entries[i].isAvailable()) continue;
        const Rect r{x0, y, x1, y + 8.1f}; const bool hot = over(r); const float k = hot || o.selected == static_cast<int>(i) ? 0.1f : 0.0f;
        draw::rect(r, {k, k, k, 1}, 1);
        draw::tint(white);
        write({r.x0, r.y0 + 1}, "   " + o.entries[i].name, 0.75f);
        if (hot && take()) { o.selected = static_cast<int>(i); chose = true; break; }
        y += 8.1f;
    }
    draw::end(); draw::flush();
    if (chose || take()) { openList->min = false; openList = nullptr; listTop = -1; }
}

// ---- Configurations -------------------------------------------------------------------------------------------
void Menu::configs() {
    const float pad = static_cast<float>(static_cast<int>(gui->padding2)); const int cols = gui->configsPerRow, rows = gui->configsPerCol;
    const float w = (secW - static_cast<float>(cols + 1) * pad) / static_cast<float>(cols), h = (secH - static_cast<float>(rows + 1) * pad) / static_cast<float>(rows);
    int index = 0; const auto next = [&] { const int i = index++; const float x = static_cast<float>(i % cols) * (w + pad) + pad + secX, y = static_cast<float>(i / cols) * (h + pad) + secY + pad; return Rect{x, y, x + w, y + h}; };
    Config& c = Config::instance();
    const auto small = [&](const Rect& r, const char* text, float radius, const Switch& paint, const char* tip, const auto& act) {
        const bool hot = over(r);
        draw::roundedInBatch({r.x0, r.y0}, {r.x1 - r.x0, r.y1 - r.y0}, gui->roundingSmoothness, hot ? paint.hover : paint.normal, radius);
        if (hot && gui->showTooltips) tooltip = tip;
        if (hot && take()) act();
        draw::fittedText({(r.x1 - r.x0) * 0.5f + r.x0, (r.y1 - r.y0) * 0.5f + r.y0}, text, white, r.x1 - r.x0 + gui->roundingOutlineSize * 2 + 4, 1, true);
    };
    for (const std::string& name : c.list()) {
        const Rect r = next(); const bool current = name == c.name, hot = over(r);
        const Rect save = current ? Rect{r.x0 + 10, r.y1 - 15, r.x1 - 10, r.y1 - 5} : Rect{r.x0 + 5, r.y1 - 15, r.x0 + 24.5f, r.y1 - 5}, bin{r.x1 - 24.5f, r.y1 - 15, r.x1 - 5, r.y1 - 5};
        outline(r, hot ? config.hover : current ? withAlpha(config.fill, config.hover.a - 0.05f) : config.fill, config.line, gui->cornerRoundness);
        if (hot && !over(save) && (current || !over(bin)) && take()) { c.save(true); c.load(name, false, false); }
        const float round = current ? 4.2f : 3.0f;
        small(save, XS("SAVE"), round, {{0, 0.9f, 0, 1}, {0, 1, 0, 1}}, XS("Save current settings to this config"), [&] { c.name = name; c.save(true); });
        if (name != c.name) small(bin, XS("DEL"), round, {{0.9f, 0, 0, 1}, {1, 0, 0, 1}}, XS("Remove this config"), [&] { removeFile(c.path(name)); });
        const float y = r.y0 + 10;
        if (secY <= y && y + height(0.9f) <= winY + winH) draw::fittedText({w * 0.5f + r.x0, y}, name, white, gui->roundingOutlineSize * 2 + w + 4, 0.9f, false, false);
    }
    const Rect r = next(); const bool hot = over(r);
    outline(r, hot ? config.hover : config.fill, config.line, gui->cornerRoundness);
    if (hot && take()) { c.save(true); c.load(std::format("new_{}", std::rand()), true, true); }
    draw::fittedText({w * 0.5f + r.x0, h * 0.5f + r.y0}, XS("+"), white, w - gui->roundingOutlineSize * 2, 2.5f);
}

// ---- Palette --------------------------------------------------------------------------------------------------
void Menu::colorPicker() {
    if (!edited) return;
    Color& c = *edited; const bool opacity = c.a != -1.0f; const float step = gui->roundingSmoothness;
    const float x = secX + 5, y = secY + 5.5f, w = secW - 100, h = winY + winH - 5 - y, right = x + w, bottom = y + h; Hsv v = toHsv(c);
    const Rect square{x, y, right, bottom}, hue{right + 5, y, right + 10, bottom}, alpha{right + 15, y, right + 20, bottom};
    const Color shown = withAlpha(c, 1);           // the gradient and the dot keep the previous color for one frame
    if (!held[0]) dragSquare = dragHue = dragAlpha = false;
    else {
        const float my = std::clamp(mouse.y, y, bottom);
        if (dragSquare || (over(square) && !dragHue && !dragAlpha)) {
            dragSquare = true; v.s = (std::clamp(mouse.x, x, right) - x) / w; v.v = 1 - (my - y) / h;
            const Color n = fromHsv(v.h, v.s, v.v); c = {n.r, n.g, n.b, c.a};
        } else if (dragHue || (over(hue) && !dragAlpha)) {
            dragHue = true; v.h = (my - y) / h; const Color n = fromHsv(v.h, v.s, v.v); c = {n.r, n.g, n.b, c.a};
        } else if (opacity && (dragAlpha || over(alpha))) { dragAlpha = true; c.a = 1 - (my - y) / h; }
    }
    const Color pure = fromHsv(v.h, 1, 1);
    gradient(square, white, pure, white, pure); vertical(square, {0, 0, 0, 0}, {0, 0, 0, 1});
    for (int i = 1; i <= 15; ++i) {
        const float a = static_cast<float>(i - 1), b = static_cast<float>(i);
        vertical({hue.x0, a * h / 15 + y, hue.x1, b * h / 15 + y}, fromHsv(a * 0.06666667f, 1, 1), fromHsv(b * 0.06666667f, 1, 1));
    }
    if (opacity) {
        constexpr Color grey{0.5f, 0.5f, 0.5f, 1};
        for (int i = 0; i < static_cast<int>(h / 5); ++i) {
            const float t = static_cast<float>(i) * 5 + y, l = alpha.x0;
            draw::rect({l, t, l + 2.5f, t + 2.5f}, white, 1); draw::rect({l + 2.5f, t, l + 5, t + 2.5f}, grey, 1);
            draw::rect({l, t + 2.5f, l + 2.5f, t + 5}, grey, 1); draw::rect({l + 2.5f, t + 2.5f, l + 5, t + 5}, white, 1);
        }
        vertical(alpha, shown, withAlpha(shown, 0));
    }
    const Vec2 spot{v.s * w + x, (1 - v.v) * h + y}, onHue{hue.x0 + 2.5f, v.h * h + y}, onAlpha{alpha.x0 + 2.5f, (1 - c.a) * h + y};
    draw::circle(spot, {4, 4}, white, step); draw::circle(onHue, {4, 4}, white, step);
    if (opacity) draw::ring(onAlpha, {4, 4}, white, step, 0.2f);
    draw::circle(spot, {3.5f, 3.5f}, shown, step); draw::circle(onHue, {3.5f, 3.5f}, pure, step);

    draw::rect({right + 25, y + 5, right + 90, h * 0.5f + y}, c, opacity ? c.a : 1);
    std::string text = std::format("Red: {}\nGreen: {}\nBlue: {}", static_cast<int>(c.r * 256.0), static_cast<int>(c.g * 256.0), static_cast<int>(c.b * 256.0));
    if (opacity) text += std::format("\nOpacity: {:.1f}%", c.a * 100);
    write({right + 25, h * 0.5f + y + 2.5f}, text, 0.75f, true);
    const bool keep = textButton({right + 25, bottom - 15, right + 55, bottom}, XS("Save"), false, 0.5f), undo = !keep && textButton({right + 60, bottom - 15, right + 90, bottom}, XS("Cancel"));
    if (!keep && !undo) return;
    if (undo) c = savedColor;
    if (previous == Modules) listReady = false;
    std::swap(tab, previous); edited = nullptr;
}

// ---- Crosshair editor -----------------------------------------------------------------------------------------
void Menu::openCrosshairEditor() {
    static_cast<CustomCrosshair*>(ModuleManager::instance->find(XS("CustomCrosshair")))->startEditing();
    show(CrosshairEditor);
}

void Menu::crosshairEditor() {
    auto& e = *static_cast<CustomCrosshair*>(ModuleManager::instance->find(XS("CustomCrosshair")));
    const float x = secX + 5, y = secY + 5.5f, w = secW - 100, h = winY + winH - 5 - y, bottom = y + h, right = x + w + 15;
    const int n = e.gridSize; const float bold = n > 32 ? 1.0f : 2.0f, thin = n > 32 ? 0.5f : 1.0f, side = std::min(w, h), cell = side / static_cast<float>(n);
    const auto span = [&](int i) {                 // start and size of a cell, without the lines around it
        float size = cell - (i == 0 || i == n / 2 - 1 ? bold : thin); if (i == n - 1) size -= thin;
        return Vec2{(i == 0 ? bold : thin) + static_cast<float>(i) * cell, size};
    };
    Color& ink = e.ink;
    for (int i = 0; i < n; ++i) for (int j = 0; j < n; ++j) {
        const Vec2 a = span(i), b = span(j); const Rect r{a.x + x, b.x + y, a.x + x + a.y, b.x + y + b.y}; std::uint8_t* p = e.pixel(i, j);
        if (p[3]) draw::rect(r, {static_cast<float>(p[0]) / 255, static_cast<float>(p[1]) / 255, static_cast<float>(p[2]) / 255, 1}, static_cast<float>(p[3]) / 255);
        if (!over(r)) continue;
        if (backend().mouseDown[0]) { const float v[] = {ink.r, ink.g, ink.b, ink.a}; for (int q = 0; q < 4; ++q) p[q] = static_cast<std::uint8_t>(static_cast<int>(v[q] * 255)); }
        if (backend().mouseDown[1]) std::fill_n(p, 4, std::uint8_t(0));
    }
    const Color line = gui->bgOutlineColor; const float ex = x + side, ey = y + side;
    draw::rect({x, y, ex + thin, y + bold}, line, line.a); draw::rect({x, y, x + bold, ey + thin}, line, line.a);
    draw::rect({ex - thin, y + bold, ex + thin, ey + thin}, line, line.a); draw::rect({x + bold, ey - thin, ex - thin, ey + thin}, line, line.a);
    for (int i = 0; i < n - 1; ++i) {
        const float at = static_cast<float>(i + 1) * cell, before = i == n / 2 - 1 ? thin : 0;
        draw::rect({x + at - before, y + bold, x + at + thin, ey - thin}, line, line.a); draw::rect({x + bold, y + at - before, ex - thin, y + at + thin}, line, line.a);
    }

    const float left = ex + 4, far = right + 6; Hsv v = toHsv(ink);
    const Rect square{left, y + 38, right + 75, bottom - 37}, hue{left, bottom - 30, far, bottom - 25}, alpha{left, bottom - 10, far, bottom - 5};
    const float sw = square.x1 - left, sh = square.y1 - square.y0, bar = far - left;
    if (!held[0]) { gridSquare = gridHue = gridAlpha = false; e.waitRelease = false; }
    else if (!e.waitRelease) {
        const float mx = std::clamp(mouse.x, left, far);
        if (gridSquare || (over(square) && !gridHue && !gridAlpha)) {
            gridSquare = true; v.s = (std::clamp(mouse.x, left, square.x1) - left) / sw; v.v = 1 - (std::clamp(mouse.y, square.y0, square.y1) - square.y0) / sh;
            const Color c = fromHsv(v.h, v.s, v.v); ink = {c.r, c.g, c.b, ink.a};
        } else if (gridHue || (over(hue) && !gridAlpha)) { gridHue = true; v.h = (mx - left) / bar; const Color c = fromHsv(v.h, v.s, v.v); ink = {c.r, c.g, c.b, ink.a}; }
        else if (gridAlpha || over(alpha)) { gridAlpha = true; ink.a = 1 - (mx - left) / bar; }
    }
    const Color pure = fromHsv(v.h, 1, 1), solid = withAlpha(ink, 1);
    gradient(square, white, pure, white, pure); vertical(square, {0, 0, 0, 0}, {0, 0, 0, 1});
    for (int i = 1; i <= 15; ++i) {
        const float a = static_cast<float>(i - 1), b = static_cast<float>(i);
        horizontal({a * bar / 15 + left, hue.y0, b * bar / 15 + left, hue.y1}, fromHsv(a * 0.06666667f, 1, 1), fromHsv(b * 0.06666667f, 1, 1));
    }
    constexpr Color grey{0.5f, 0.5f, 0.5f, 1}; const float mid = bottom - 7.5f;
    for (int i = 0; i < static_cast<int>(bar / 5); ++i) {
        const float l = static_cast<float>(i) * 5 + left;
        draw::rect({l, mid - 2.5f, l + 2.5f, mid}, white, 1); draw::rect({l, mid, l + 2.5f, mid + 2.5f}, grey, 1);
        draw::rect({l + 2.5f, mid - 2.5f, l + 5, mid}, grey, 1); draw::rect({l + 2.5f, mid, l + 5, mid + 2.5f}, white, 1);
    }
    horizontal(alpha, solid, withAlpha(ink, 0));
    const float step = gui->roundingSmoothness; const Vec2 spot{v.s * sw + left, (1 - v.v) * sh + square.y0}, onHue{v.h * bar + left, bottom - 27.5f}, onAlpha{(1 - ink.a) * bar + left, mid};
    draw::circle(spot, {3, 3}, white, step); draw::circle(onHue, {3, 3}, white, step); draw::ring(onAlpha, {3, 3}, white, step, 0.2f);
    draw::circle(spot, {2.5f, 2.5f}, solid, step); draw::circle(onHue, {2.5f, 2.5f}, pure, step);
    draw::rect({ex + 108, y + 22, right + 75, y + 36}, ink, ink.a);

    static constexpr int sizes[] = {16, 32, 64};
    for (int i = 0; i < 3; ++i) {
        const float a = ex + 4 + static_cast<float>(i) * 35;
        if (textButton({a, y + 22, a + 30, y + 36}, std::format("{0}x{0}", sizes[i]))) { e.gridSize = sizes[i]; e.fromImage = false; return; }
    }
    const Rect save{right + 10, bottom - 35, right + 40, bottom - 20}, wipe{right + 45, bottom - 35, right + 75, bottom - 20}, load{right + 10, bottom - 15, right + 40, bottom}, cancel{right + 45, bottom - 15, right + 75, bottom};
    if (gui->showTooltips && over(save)) tooltip = XS("Saves the crosshair. If a crosshair has been loaded, it'll be overwritten!");
    if (textButton(save, XS("Save"), false, 0.5f)) { show(ModuleSettings); e.saveDrawing(); return; }
    if (gui->showTooltips && over(wipe)) tooltip = XS("Resets the grid");
    if (textButton(wipe, XS("Reset"))) { e.clearDrawing(); return; }
    if (gui->showTooltips && over(load)) tooltip = XS("Loads the current crosshair into the grid");
    if (textButton(load, XS("Load"))) { e.loadDrawing(); return; }
    if (gui->showTooltips && over(cancel)) tooltip = XS("Return to the settings screen without changes");
    if (textButton(cancel, XS("Cancel"))) { show(ModuleSettings); return; }
    write({left, y}, XS("Left mouse button: Set pixel\nRight mouse button: Remove pixel"), 1);
}

// ---- Bulle d'aide ---------------------------------------------------------------------------------------------
void Menu::showTooltip() {
    if (tooltip.empty()) return;
    const GuiData g = getGuiData(); const float w = width(tooltip, 0.9f);
    float x = mouse.x + 3; if (g.width <= w + x + 2) x = mouse.x - (w + 5);
    x = std::max(0.0f, std::min(x, g.width - 2 - w - 2)); const float y = std::min(mouse.y - 10, g.height - 8.1f - 2);
    const Rect r{x - 2, y - 2, x + w + 6, y + 10.1f}; constexpr Color line{0.19607843f, 0.19607843f, 0.19607843f, 1};
    draw::rect(r, {0.07058824f, 0.07058824f, 0.07058824f, 1}, 1);
    draw::rect({r.x0 - 0.25f, r.y0 - 0.25f, r.x1 + 0.25f, r.y0 + 0.25f}, line, 1); draw::rect({r.x0 - 0.25f, r.y0, r.x0 + 0.25f, r.y1}, line, 1);
    draw::rect({r.x1 - 0.25f, r.y0, r.x1 + 0.25f, r.y1}, line, 1); draw::rect({r.x0 - 0.25f, r.y1 - 0.25f, r.x1 + 0.25f, r.y1 + 0.25f}, line, 1);
    write({x + 2, y}, tooltip, 0.9f);
    tooltip.clear();
}

// ---- HUD editor -----------------------------------------------------------------------------------------------
void Menu::hudEditor() {
    if (std::exchange(leaveEditor, false)) { chosen = nullptr; listReady = false; previous = tab; tab = Modules; return; }
    const GuiData g = getGuiData(); const Color dark = withAlpha(gui->darkBackdropColor, gui->progress1);
    draw::begin(draw::Triangles); draw::color(dark);
    draw::vertex(0, 0); draw::vertex(0, g.height); draw::vertex(g.width, 0); draw::vertex(0, g.height); draw::vertex(g.width, g.height); draw::vertex(g.width, 0);
    const Color guide = white;
    if (middleX) draw::rect({0, g.height * 0.5f - 0.5f, g.width, g.height * 0.5f + 0.5f}, guide, 1);
    if (middleY) draw::rect({g.width * 0.5f - 0.5f, 0, g.width * 0.5f + 0.5f, g.height}, guide, 1);
    const std::string back = XS("Back"); const Vec2 size{width(back, 1.5f), height(1.5f)}, at{g.width * 0.5f - size.x * 0.5f, g.height * 0.5f - size.y * 0.5f};
    const Rect r{at.x - 4, at.y - 2, at.x + size.x + 4, at.y + size.y + 2};
    draw::roundedInBatch({r.x0, r.y0}, {r.x1 - r.x0, r.y1 - r.y0}, gui->roundingSmoothness, over(r) ? accent.hover : accent.fill, gui->roundnessRadius);
    draw::end();
    write(at, back, 1.5f, true);
    draw::flush();
    for (const auto& m : ModuleManager::instance->modules) {
        if (!m->isHudModule() || !m->enabled) continue;
        auto& h = static_cast<HudModule&>(*m);
        h.renderInEditor(true);
        if (&h != chosen) { draw::flush(); continue; }
        const Vec2 p = h.getPosition(h.x, h.y), s = h.getSize();
        draw::begin(draw::LineStrip); draw::colorRGBA(0, 0, 0.75f, 0.5f);
        draw::vertex(p.x, p.y); draw::vertex(p.x, p.y + s.y + 1); draw::vertex(p.x + s.x + 1, p.y + s.y + 1); draw::vertex(p.x + s.x + 1, p.y); draw::vertex(p.x, p.y);
        draw::end();
        draw::flush();
    }
    const std::int64_t now = clockMillis();
    for (int i = 0; i < 4; ++i) {                  // arrow key held: one step every 16 ms after 250 ms
        if (!isKeyboardDown(Left + i) || isKeyboardDown(Left + (i + 2) % 4) || !elapsed(arrowDown[i], now, 250) || !elapsed(arrowRepeat[i], now, 16)) continue;
        arrowRepeat[i] = now; moveChosen(Left + i);
    }
}

void Menu::place(HudModule& m, Vec2 at) {          // the anchor becomes the nearest corner
    const GuiData g = getGuiData(); const Vec2 s = m.getSize(); const bool right = g.width * 0.5f <= at.x, low = g.height * 0.5f <= at.y;
    m.anchor.selected = right + 2 * low;
    m.x = std::max(0.0f, right ? g.width - at.x - s.x : at.x); m.y = std::max(0.0f, low ? g.height - at.y - s.y : at.y);   // 0x1b2890
}

void Menu::moveChosen(int k) {
    if (!chosen) return;
    const GuiData g = getGuiData(); Vec2 p = chosen->getPosition(chosen->x, chosen->y); const float step = static_cast<float>(gui->moduleMoveSpeed);
    switch (k - Left) { case 0: p.x -= step; break; case 1: p.y -= step; break; case 2: p.x += step; break; case 3: p.y += step; break; default: return; }
    const auto inside = [](float v, float max) { return max < v ? max : std::max(0.0f, v); };
    place(*chosen, {inside(p.x, g.width), inside(p.y, g.height)});
}

void Menu::moved() {
    if (!gui || !gui->enabled || tab != HudEditor || !moving || !moved_) return;
    const auto& b = backend(); const GuiData g = getGuiData();
    const Vec2 m = pointer(), s = moved_->getSize(); Vec2 p{m.x - grab.x, m.y - grab.y};
    const auto near = [](float v, float middle) { return middle - 7.5f <= v && v < middle + 7.5f; };
    moved_->centeredVertically = middleY = near(m.x, g.width * 0.5f);
    moved_->centeredHorizontally = middleX = near(m.y, g.height * 0.5f);
    if (middleY) p.x = g.width * 0.5f - s.x * 0.5f;
    if (middleX) p.y = g.height * 0.5f - s.y * 0.5f;
    place(*moved_, p);
}

// ---- Mouse and keyboard ---------------------------------------------------------------------------------------
void Menu::wheel(bool up) {
    if (tab == HudEditor) return;
    if (up) { --pendingWheel; settingScroll = std::max(1, settingScroll) - 1; } else { ++pendingWheel; ++settingScroll; }
}

int Menu::bindConflict(int code) {
    const int menu = gui->key, eject = globals().eject;
    if (keySetting->value == &gui->key && code == eject) return 1;
    return keySetting->value == &globals().eject && code == menu ? 2 : 0;
}

void Menu::button(int which, bool down) {
    if (which >= 1 && which <= 3 && getLocalPlayer()) { held[which - 1] = down; if (down) clicked[which - 1] = true; }   // 0xccf30
    if (!gui || !gui->enabled || which < 1) return;
    if (tab == HudEditor) {
        if (!down) { if (which == 1) { moving = middleX = middleY = false; moved_ = nullptr; } return; }   // 0x4807d0
        const GuiData g = getGuiData(); const Vec2 m = pointer();
        for (const auto& each : ModuleManager::instance->modules) {   // 0x480320
            if (!each->isHudModule() || !each->enabled) continue;
            auto& h = static_cast<HudModule&>(*each);
            if (!h.isHovered(m.x, m.y)) continue;
            if (which == 2) { selected = &h; previous = tab; tab = ModuleSettings; return; }
            moving = true; moved_ = chosen = &h; const Vec2 p = h.getPosition(h.x, h.y); grab = {m.x - p.x, m.y - p.y};
            return;
        }
        const std::string back = XS("Back"); const Vec2 s{width(back), height()}; const float x = g.width * 0.5f - s.x * 0.5f - 4, y = g.height * 0.5f - s.y * 0.5f - 2;
        if (which == 1 && x <= m.x && m.x < x + s.x + 8 && y <= m.y && m.y < y + s.y + 4) leaveEditor = true;
        return;
    }
    if (!down || !waitingKey || !keySetting) return;   // 0x47e570: waiting for a key, a button works too
    int& v = *static_cast<int*>(keySetting->value);
    if (which == 1) {
        if (keySetting->value == &gui->key) { message("{}You can't unbind the key to open the mod menu!"); return; }
        v = 0; waitingKey = false; return;
    }
    const int code = (which == 4 ? -1 : which < 4 ? which - 1 : which - 2) - 100;
    if (const int c = bindConflict(code)) message(c == 1 ? "{}You can't bind the key to open the mod menu to the same key as ejecting the client!" : "{}You can't bind the eject key to the same key as opening the mod menu!");
    else v = code;
    waitingKey = false;
}

void Menu::close() {
    searching = false; search.clear(); listReady = false;
    if (gui->enabled) gui->disable();
}

void Menu::key(int k, bool down, bool& cancel) {
    gui = static_cast<ClickGui*>(ModuleManager::instance->find(XS("ClickGui")));
    if (!down) return;
    if (!gui->enabled) { if (searching) { searching = false; search.clear(); } return; }
    if (k == gui->getKey() && gui->opening) { gui->opening = false; return; }   // the press that has just opened the menu
    cancel = true;
    if (tab == HudEditor) {
        if (k == Escape) { listReady = false; tab = Modules; previous = HudEditor; chosen = nullptr; }
        else if (k >= Left && k < Left + 4) { arrowDown[k - Left] = clockMillis(); arrowRepeat[k - Left] = 0; moveChosen(k); }
        return;
    }
    if (waitingKey && keySetting) {
        if (k != Escape) {
            if (const int c = bindConflict(k)) message(c == 1 ? "{}You can't bind the key to open the mod menu to the same key as ejecting the client!" : "{}You can't bind the eject key to the same key as opening the mod menu!");
            else *static_cast<int*>(keySetting->value) = k;
        }
        waitingKey = false; return;
    }
    if (k == Escape) { close(); return; }
    if (searching) {
        if (k == Backspace) {
            if (search.empty()) return;
            listReady = false; if (isKeyboardDown(Control)) search.clear(); else search.pop_back();
        } else if (search.size() != 0x22 && std::string_view("ABCDEFGHIJKLMNOPQRSTUVWXYZ1234567890").find(static_cast<char>(k)) != std::string_view::npos) {
            search += static_cast<char>(k); search = lower(search);
            gridScroll = 0; settingScroll = 0; pendingWheel = 0; listReady = false;
        }
        return;
    }
    if (k == gui->getKey()) { close(); return; }
    if (!gui->disableOnMove) return;
    for (const GameKey move : {KeyForward, KeyBack, KeyLeft, KeyRight}) if (k == getGameKey(move)) { gui->disable(); cancel = false; return; }
}
