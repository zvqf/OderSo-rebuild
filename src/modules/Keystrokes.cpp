#include "Keystrokes.h"
#include <algorithm>
#include <cmath>
#include <format>
#include "../core/Memory.h"
#include "../sdk/Game.h"

Keystrokes::Keystrokes() : HudModule(0, Category::Category0, XS("Displays keystrokes")) {
    keyColors.fill({1, 1, 1, 1});
    font.add(XS("Noto Sans"), 0).add(XS("Mojangles"), 1);
    addEnum(XS("Font"), XS(""), &font, 0);
    addBool(XS("Shadow"), XS("Displays a shadow behind the text"), &shadow, false);
    addBool(XS("Rainbow text"), XS("Rainbow colored text"), &rainbowText, false);
    addColor(XS("Text color"), XS("Custom text color"), &textColor, Color{1.0f, 1.0f, 1.0f, -1.0f}, [this] { return !rainbowText; });
    addFloat(XS("Size"), XS("Size of the mod"), &size, 1.0f, 0.5f, 2.0f);
    addFloat(XS("Horizontal padding"), XS("Horizontal padding between boxes"), &horizontalPadding, 2.0f, 0.0f, 5.0f);
    addFloat(XS("Vertical padding"), XS("Vertical padding between boxes"), &verticalPadding, 2.0f, 0.0f, 5.0f);
    addFloat(XS("Smoothness"), XS("Smoothness of rounded corners"), &smoothness, 10.0f, 1.0f, 45.0f);
    addFloat(XS("Radius"), XS(""), &radius, 4.199999809265137f, 0.10000000149011612f, 15.0f);
    addBool(XS("Animation"), XS("Fades the color when pressing or unpressing"), &animation, true);
    addFloat(XS("Animation speed"), XS("The speed of the fading"), &animationSpeed, 6.0f, 2.0f, 12.0f, [this] { return animation; });
    addColor(XS("Pressed"), XS("Color when a key is pressed"), &pressed, Color{0.0f, 0.0f, 0.0f, 1.0f});
    addColor(XS("Unpressed"), XS("Color when a key is not pressed"), &unpressed, Color{0.0f, 0.0f, 0.0f, 0.5f});
    addBool(XS("Jump"), XS("Shows the jump key"), &jump, true);
    addFloat(XS("Jump width"), XS("Width of the jump bar"), &jumpWidth, 20.0f, 2.0f, 50.0f, [this] { return jump; });
    addFloat(XS("Jump height"), XS("Height of the jump bar"), &jumpHeight, 1.0f, 0.5f, 10.0f, [this] { return jump; });
    addBool(XS("Sneak"), XS("Shows the sneak key"), &sneak, false);
    addBool(XS("Mouse"), XS("Shows the mouse buttons"), &mouse, true);
    addBool(XS("Left CPS"), XS("Shows CPS for the left mouse button"), &leftCPS, true, [this] { return mouse; });
    addBool(XS("Right CPS"), XS("Shows CPS for the right mouse button"), &rightCPS, true, [this] { return mouse; });
}

// 0x3769c0
std::string Keystrokes::getName() {
    return XS("Keystrokes");
}

// 0x376b30
std::string Keystrokes::getTranslationKey() {
    return XS("mod.keystrokes.name");
}

// 0x376cc0
void Keystrokes::onEnable() {
    keyColors.fill(unpressed);
}

// 0x377a00
void Keystrokes::initPosition() {
    if (x != -1.0f || y != -1.0f) return;
    x = 10.0f;
    y = 84.0f;
    anchor.selected = 2;
}

// 0x377c40
void Keystrokes::render() {
    if (!sdk::getLocalPlayer()) return;
    rainbowColor = rainbow();
    sdk::draw::tint({1, 1, 1, 1});
    const Vec2 p = getPosition(x, y);
    const float col = horizontalPadding + 20.0f, row = verticalPadding + 20.0f, full = col + col + 20.0f, key = size * 20.0f;
    sdk::draw::begin(sdk::draw::Triangles);
    drawKey(sdk::getGameKey(sdk::KeyForward), 0, {size * col + p.x, p.y}, {key, key});
    drawKey(sdk::getGameKey(sdk::KeyLeft), 1, {p.x, row * size + p.y}, {key, key});
    drawKey(sdk::getGameKey(sdk::KeyBack), 2, {size * col + p.x, size * row + p.y}, {key, key});
    drawKey(sdk::getGameKey(sdk::KeyRight), 3, {size * col * 2.0f + p.x, size * row + p.y}, {key, key});
    float extra = 0.0f;
    if (jump) {
        const Vec2 at{p.x, (row + row) * size + p.y}, s{full * size, 15.0f * size};
        fadeColor(keyColors[4], pressed, unpressed, sdk::isKeyboardDown(sdk::getGameKey(sdk::KeyJump)), animation, animationSpeed);
        sdk::draw::roundedInBatch(at, s, smoothness, keyColors[4], radius);
        const float bx = jumpWidth * -0.5f * size + at.x + s.x * 0.5f, by = jumpHeight * -0.5f * size + at.y + s.y * 0.5f;
        const Color c = rainbowText ? rainbowColor : textColor;
        sdk::draw::rect({bx, by, jumpWidth * size + bx, jumpHeight * size + by}, c, 1.0f);
        extra = verticalPadding + 15.0f;
    }
    if (sneak) {
        drawKey(sdk::getGameKey(sdk::KeySneak), 5, {p.x, (row + row + extra) * size + p.y}, {full * size, size * 15.0f});
        extra = extra + verticalPadding + 15.0f;
    }
    if (mouse) {
        const float half = full * 0.5f;
        const Vec2 s{(half - horizontalPadding * 0.5f) * size, key};
        const float top = (row + row + extra) * size + p.y;
        drawButton(0, 6, {p.x, top}, s);
        drawButton(1, 7, {(half + horizontalPadding * 0.5f) * size + p.x, top}, s);
    }
    sdk::draw::end();
}

// 0x378460
Vec2 Keystrokes::getSize() {
    float h = verticalPadding + 40.0f;
    if (jump) h += verticalPadding + 15.0f;
    if (sneak) h += verticalPadding + 15.0f;
    if (mouse) h += verticalPadding + 20.0f;
    const float w = horizontalPadding + 20.0f;
    return {(w + w + 20.0f) * size, h * size};
}

void Keystrokes::drawKey(int k, int slot, Vec2 at, Vec2 s) {
    const int f = font.selected == 1 ? 6 : 7;
    const std::string label = sdk::keyName(k);
    const Vec2 t{s.x * 0.5f + at.x - sdk::getTextWidth(label, size, f) * 0.5f, s.y * 0.5f + at.y - sdk::getTextHeight(size, f) * 0.5f};
    fadeColor(keyColors[slot], pressed, unpressed, sdk::isKeyboardDown(k), animation, animationSpeed);
    sdk::draw::roundedInBatch(at, s, smoothness, keyColors[slot], radius);
    sdk::drawText(t, label, rainbowText ? rainbowColor : textColor, size, f, shadow);
}

void Keystrokes::drawButton(int button, int slot, Vec2 at, Vec2 s) {
    const int f = font.selected == 1 ? 6 : 7;
    fadeColor(keyColors[slot], pressed, unpressed, sdk::backend().mouseDown[button], animation, animationSpeed);
    sdk::draw::roundedInBatch(at, s, smoothness, keyColors[slot], radius);
    const std::string label = button == 0 ? XS("LMB") : XS("RMB");
    const bool cps = button == 0 ? leftCPS : rightCPS;
    const float h = sdk::getTextHeight(size, f);
    const Color c = rainbowText ? rainbowColor : textColor;
    const Vec2 t{s.x * 0.5f + at.x - sdk::getTextWidth(label, size, f) * 0.5f, s.y * 0.5f + at.y - h * 0.5f - (cps ? size * 3.0f : 0.0f)};
    sdk::drawText(t, label, c, size, f, shadow);
    if (!cps) return;
    const std::string n = std::to_string(button == 0 ? sdk::backend().leftCps : sdk::backend().rightCps);
    sdk::drawText({s.x * 0.5f + at.x - sdk::getTextWidth(n, size, f) * 0.5f, t.y + h + size}, n, c, size, f, shadow);
}
