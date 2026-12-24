#include "Tablist.h"
#include <algorithm>
#include <cmath>
#include <format>
#include "../core/Memory.h"
#include "../sdk/Game.h"

Tablist::Tablist() : Module(9, Category::Category0, XS("Displays the name of every user on the server.")) {
    font.add(XS("Noto Sans"), 0).add(XS("Mojangles"), 1);
    addEnum(XS("Font"), XS(""), &font, 0);
    addBool(XS("Shadow"), XS("Displays a shadow behind the text"), &shadow, true);
    addBool(XS("Rainbow text"), XS(""), &rainbowText, false);
    addColor(XS("Text color"), XS(""), &textColor, Color{1.0f, 1.0f, 1.0f, 1.0f}, [this] { return !rainbowText; });
    addBool(XS("Background"), XS(""), &background, true);
    addColor(XS("Background color"), XS(""), &backgroundColor, Color{0.0f, 0.0f, 0.0f, 0.30000001192092896f}, [this] { return background; });
    addBool(XS("Outline"), XS(""), &outline, false, [this] { return background; });
    addFloat(XS("Outline size"), XS(""), &outlineSize, 1.0f, 1.0f, 4.0f, [this] { return background && outline; });
    addColor(XS("Outline color"), XS(""), &outlineColor, Color{0.0f, 0.0f, 0.0f, 0.6000000238418579f}, [this] { return background && outline; });
    addBool(XS("Round corners"), XS(""), &roundCorners, true, [this] { return background; });
    addFloat(XS("Roundness"), XS(""), &roundness, 10.0f, 0.5f, 45.0f, [this] { return background && roundCorners; });
    addFloat(XS("Radius"), XS(""), &radius, 4.199999809265137f, 0.10000000149011612f, 15.0f, [this] { return background && roundCorners; });
    addBool(XS("Player count"), XS("Shows the amount of players on the server"), &playerCount, true);
    addInt(XS("Max columns"), XS(""), &maxColumns, 10, 1, 20);
    addInt(XS("Max rows"), XS(""), &maxRows, 5, 1, 7);
    addFloat(XS("Text size"), XS("Size of the name text"), &textSize, 1.0f, 0.10000000149011612f, 2.0f);
    addBool(XS("Display heads"), XS("Displays the player's heads"), &displayHeads, false);
    addBool(XS("Isometric heads"), XS("Displays the heads in an isometric view"), &isometricHeads, false, [this] { return displayHeads; });
}

// 0x487120
std::string Tablist::getName() {
    return XS("Tablist");
}

// 0x67ae0
bool Tablist::isHold() {
    return true;
}
