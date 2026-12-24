#include "ConDisplay.h"
#include <algorithm>
#include <cmath>
#include <format>
#include "../core/Memory.h"
#include "../sdk/Game.h"

ConDisplay::ConDisplay() : HudModule(0, Category::Category0, XS("Displays controller input")) {
    font.add(XS("Noto Sans"), 0).add(XS("Mojangles"), 1);
    addEnum(XS("Font"), XS(""), &font, 0);
    addBool(XS("Shadow"), XS("Displays a shadow behind the text"), &shadow, false);
    addBool(XS("Rainbow text"), XS("Rainbow colored text"), &rainbowText, false);
    addColor(XS("Text color"), XS("Custom text color"), &textColor, Color{1.0f, 1.0f, 1.0f, -1.0f}, [this] { return !rainbowText; });
    addFloat(XS("Size"), XS("Size of the mod"), &size, 1.0f, 0.5f, 2.0f);
    addFloat(XS("Smoothness"), XS("Smoothness of rounded corners"), &smoothness, 10.0f, 1.0f, 45.0f);
    addFloat(XS("Radius"), XS("Radius of the background of trigger and shoulder buttons"), &radius, 4.199999809265137f, 0.10000000149011612f, 15.0f);
    addBool(XS("Animation"), XS("Fades the color when pressing or unpressing"), &animation, true);
    addFloat(XS("Animation speed"), XS("The speed of the fading"), &animationSpeed, 6.0f, 2.0f, 12.0f, [this] { return animation; });
    buttonLayout.add(XS("Generic"), 0).add(XS("Xbox"), 1).add(XS("PlayStation"), 2).add(XS("Nintendo Switch"), 3);
    addEnum(XS("Button layout"), XS("Different button layout modes"), &buttonLayout, 0);
    addColor(XS("Background"), XS("Background/Unpressed button color"), &background, Color{0.20000000298023224f, 0.20000000298023224f, 0.20000000298023224f, 1.0f});
    addColor(XS("Pressed"), XS("Pressed button color"), &pressed, Color{1.0f, 0.0f, 0.0f, 1.0f});
    addColor(XS("Stick unpressed"), XS("Stick color if not pressed"), &stickUnpressed, Color{0.6000000238418579f, 0.6000000238418579f, 0.6000000238418579f, 1.0f});
    addColor(XS("Stick pressed"), XS("Stick color if pressed"), &stickPressed, Color{0.800000011920929f, 0.800000011920929f, 0.800000011920929f, 1.0f});
}

// 0x3d4d70
std::string ConDisplay::getName() {
    return XS("ConDisplay");
}

// 0x3d4ee0
std::string ConDisplay::getTranslationKey() {
    return XS("mod.con_display.name");
}

// 0x3d5070
void ConDisplay::onEnable() {
    for (int i = 0; i < 12; ++i) colors[i] = background;
    colors[12] = colors[13] = stickUnpressed;
}

// 0x3d50f0
std::vector<std::string> ConDisplay::getAliases() {
    return {XS("controllerdisplay")};
}

// 0x3d8350
void ConDisplay::initPosition() {
    if (x != -1.0f || y != -1.0f) return;
    x = 80.0f;
    y = 84.0f;
    anchor.selected = 2;
}

// 0x3d8590
void ConDisplay::render() {
    rainbowColor = rainbow();
    sdk::draw::tint({1, 1, 1, 1});
    const Vec2 p = getPosition(x, y);
    const float text = sdk::getTextHeight(size, fontId());
    const float row = size * 3.0f + text;                   // height of a trigger
    const float top = row + row + size * 4.0f;
    drawShoulder(0, {size * 5.0f + p.x, p.y});
    drawShoulder(1, {size * 45.0f + p.x, p.y});
    drawShoulder(2, {size * 5.0f + p.x, size * 2.0f + (row + p.y)});
    drawShoulder(3, {size * 45.0f + p.x, size * 2.0f + (row + p.y)});
    const bool ps = buttonLayout.selected == 2, nintendo = buttonLayout.selected == 3;
    drawStick(0, {p.x, p.y + top + (ps ? size * 35.0f : 0.0f)});
    drawStick(1, {size * 40.0f + p.x, size * 35.0f + p.y + top});
    // Nintendo: A/B and X/Y are swapped
    drawFace(nintendo ? 0 : 1, {size * 60.5f + p.x, size * 10.5f + p.y + top});
    drawFace(nintendo ? 1 : 0, {size * 49.5f + p.x, size * 21.5f + p.y + top});
    drawFace(nintendo ? 2 : 3, {size * 49.5f + p.x, size * 0.5f + p.y + top});
    drawFace(nintendo ? 3 : 2, {size * 38.5f + p.x, size * 10.5f + p.y + top});
    drawPad({p.x, p.y + top + (ps ? 0.0f : size * 35.0f)});
}

// 0x3d8bb0
Vec2 ConDisplay::getSize() {
    const float h = size * 3.0f + sdk::getTextHeight(size, font.selected == 1 ? 6 : 7);
    return {size * 70.0f, h + h + size * 4.0f + size * 70.0f};
}

int ConDisplay::fontId() const {
    return font.selected == 1 ? 6 : 7;
}

Color ConDisplay::labelColor() const {
    return rainbowText ? rainbowColor : textColor;
}

void ConDisplay::drawShoulder(int i, Vec2 at) {
    static constexpr const char* labels[3][4] = {{"LT", "RT", "LS", "RS"}, {"L2", "R2", "L1", "R1"}, {"ZL", "ZR", "L", "R"}};
    const int layout = buttonLayout.selected == 3 ? 2 : buttonLayout.selected == 2 ? 1 : 0;
    const std::string label = labels[layout][i];
    const bool down = i < 2 ? sdk::backend().triggers[i] > 0.0f : sdk::isPadDown(8 + i);
    fadeColor(colors[i], pressed, background, down, animation, animationSpeed);
    const float w = size * 20.0f, h = size * 3.0f + sdk::getTextHeight(size, fontId());
    sdk::draw::rounded(at, {w, h}, smoothness, colors[i], radius);
    sdk::drawText({w * 0.5f + at.x - sdk::getTextWidth(label, size, fontId()) * 0.5f, h * 0.5f + at.y - sdk::getTextHeight(size, fontId()) * 0.5f}, label, labelColor(), size, fontId(), shadow);
}

void ConDisplay::drawStick(int i, Vec2 at) {
    static constexpr const char* labels[3][2] = {{"LS", "RS"}, {"L3", "R3"}, {"L", "R"}};
    const int layout = buttonLayout.selected == 3 ? 2 : buttonLayout.selected == 2 ? 1 : 0;
    const std::string label = labels[layout][i];
    const Vec2 axis = sdk::backend().sticks[i];
    fadeColor(colors[12 + i], stickPressed, stickUnpressed, sdk::isPadDown(8 + i), animation, animationSpeed);
    sdk::draw::begin(sdk::draw::Triangles);
    const float r = size * 15.0f, inner = size * 7.5f;
    sdk::draw::circle({r + at.x, r + at.y}, {r, r}, background, smoothness);
    sdk::draw::circle({axis.x * inner + at.x + r, at.y + r - axis.y * inner}, {inner, inner}, colors[12 + i], smoothness);
    sdk::draw::end();
    sdk::drawText({sdk::getTextWidth(label, size, fontId()) * -0.5f + axis.x * inner + at.x + r, sdk::getTextHeight(size, fontId()) * -0.5f + (r + at.y - inner * axis.y)}, label, labelColor(), size, fontId(), shadow);
}

void ConDisplay::drawFace(int button, Vec2 at) {
    fadeColor(colors[4 + button], pressed, background, sdk::isPadDown(button), animation, animationSpeed);
    sdk::draw::begin(sdk::draw::Triangles);
    const float r = size * 6.0f;
    const Vec2 c{at.x + r, at.y + r};
    sdk::draw::circle(c, {r, r}, colors[4 + button], smoothness);
    if (buttonLayout.selected != 2) {
        sdk::draw::end();
        static constexpr const char* names[] = {"A", "B", "X", "Y"};
        const std::string label = names[button];
        sdk::drawText({r + at.x - sdk::getTextWidth(label, size, fontId()) * 0.5f, r + at.y - sdk::getTextHeight(size, fontId()) * 0.5f}, label, labelColor(), size, fontId(), shadow);
        return;
    }
    const float half = r * 0.5f;
    if (button == 0) {                                      // croix
        const Color blue{0.62352943f, 0.7176471f, 0.8901961f, 1.0f};
        sdk::draw::line({c.x - half, c.y - half}, {c.x + half, c.y + half}, 0.4f, blue);
        sdk::draw::line({c.x - half, c.y + half}, {c.x + half, c.y - half}, 0.4f, blue);
    } else if (button == 1) {                               // rond
        sdk::draw::ring(c, {r * 0.7f, r * 0.7f}, {0.827451f, 0.5294118f, 0.5686275f, 1.0f}, 2.5f, 0.4f);
    } else if (button == 2) {                               // square
        const Color pink{0.7529412f, 0.6431373f, 0.7921569f, 1.0f};
        const float x0 = c.x - half, y0 = c.y - half, x1 = c.x + half, y1 = c.y + half, t = 0.4f;
        sdk::draw::rect({x0 - t, y0 - t, x1 + t, y0 + t}, pink, 1.0f);
        sdk::draw::rect({x0 - t, y0, x0 + t, y1}, pink, 1.0f);
        sdk::draw::rect({x1 - t, y0, x1 + t, y1}, pink, 1.0f);
        sdk::draw::rect({x0 - t, y1 - t, x1 + t, y1 + t}, pink, 1.0f);
    } else {                                                // triangle: a large and a small one, the ring between them
        sdk::draw::color(Color{0.5137255f, 0.78039217f, 0.8156863f, 1.0f});
        const float big = r * 0.8f, small = big - 2.0f, k = 0.8660254f;
        const Vec2 a{c.x, c.y - big}, b{c.x - big * k, c.y + big * 0.5f}, d{c.x + big * k, c.y + big * 0.5f};
        const Vec2 ia{c.x, c.y - small}, ib{c.x - small * k, c.y + small * 0.5f}, id{c.x + small * k, c.y + small * 0.5f};
        for (const Vec2 v : {a, b, ia, b, ib, ia, a, ia, d, ia, id, d, b, d, ib, d, id, ib}) sdk::draw::vertex(v.x, v.y);
    }
    sdk::draw::end();
}

void ConDisplay::drawPad(Vec2 at) {
    for (int i = 0; i < 4; ++i) fadeColor(colors[8 + i], pressed, background, sdk::isPadDown(4 + i), animation, animationSpeed);
    sdk::draw::begin(sdk::draw::Triangles);
    const float full = size * 30.0f, half = full * 0.5f, arm = size * 7.5f * 0.5f;
    const float cx = at.x + half, cy = at.y + half, l = cx - arm, r = cx + arm, t = cy - arm, b = cy + arm;
    const auto branch = [&](sdk::draw::Rect q, const Color& c, Vec2 v0, Vec2 v1, Vec2 v2) {
        sdk::draw::rect(q, c, 1.0f);
        for (const Vec2 v : {v0, v1, v2}) sdk::draw::vertex(v.x, v.y);
    };
    branch({l, at.y, r, t}, colors[8], {l, t}, {cx, cy}, {r, t});
    branch({l, b, r, at.y + full}, colors[9], {l, b}, {r, b}, {cx, cy});
    branch({at.x, t, l, b}, colors[10], {l, t}, {l, b}, {cx, cy});
    branch({r, t, at.x + full, b}, colors[11], {r, t}, {cx, cy}, {r, b});
    sdk::draw::end();
}
