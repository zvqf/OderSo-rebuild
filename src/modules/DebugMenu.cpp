#include "DebugMenu.h"
#include <algorithm>
#include <cmath>
#include <format>
#include "../core/Memory.h"
#include "../sdk/Game.h"

DebugMenu::DebugMenu() : Module(114, Category::Category0, XS("Displays information like Minecraft Java's F3 debug menu")) {
    removeSetting(XS("Visible"));
    addBool(XS("World information"), XS("Displays various information about the world"), &worldInformation, true);
    addBool(XS("Device information"), XS("Displays some information about your device and the hit target"), &deviceInformation, true);
    addBool(XS("Crosshair"), XS("Displays a custom crosshair showing the three axis"), &crosshair, true);
    addBool(XS("Ignore paper doll"), XS("Ignores whether the paper doll is rendered or not"), &ignorePaperDoll, false);
    blockLightFormat.add(XS("Sky, Block"), 1);
    addEnum(XS("Block light format"), XS("The light format to use for block light level"), &blockLightFormat, 0, [this] { return worldInformation; });
    addBool(XS("Background"), XS("Renders a background behind the text"), &background, true);
    addColor(XS("Background color"), XS(""), &backgroundColor, Color{0.3137255012989044f, 0.3137255012989044f, 0.3137255012989044f, 0.5647059082984924f}, [this] { return background; });
    font.add(XS("Noto Sans"), 0).add(XS("Mojangles"), 1);
    addEnum(XS("Font"), XS(""), &font, 0);
    addBool(XS("Shadow"), XS("Displays a shadow behind the text"), &shadow, true);
    addBool(XS("Rainbow text"), XS(""), &rainbowText, false);
    addColor(XS("Text color"), XS(""), &textColor, Color{1.0f, 1.0f, 1.0f, -1.0f}, [this] { return !rainbowText; });
    addBool(XS("Version"), XS("Shows your Minecraft version"), &version, true, [this] { return worldInformation; });
    addBool(XS("FPS"), XS("Shows your FPS"), &fps, true, [this] { return worldInformation; });
    addBool(XS("World"), XS("Shows information about the current world"), &world, true, [this] { return worldInformation; });
    addBool(XS("Server"), XS("Shows the server IP"), &server, true, [this] { return worldInformation; });
    addBool(XS("Ping"), XS("Shows your ping"), &ping, true, [this] { return worldInformation; });
    addBool(XS("Player"), XS("Shows information about the player"), &player, true, [this] { return worldInformation; });
    addBool(XS("Item"), XS("Shows information about the held item"), &item, true, [this] { return worldInformation; });
    addBool(XS("Hardware"), XS("Shows information about your hardware"), &hardware, true, [this] { return deviceInformation; });
    addBool(XS("Hit target"), XS("Shows information about the block or entity you're looking at"), &hitTarget, true, [this] { return deviceInformation; });
}

// 0x2c7a60
std::string DebugMenu::getName() {
    return XS("DebugMenu");
}

// 0x2c7bc0
std::string DebugMenu::getTranslationKey() {
    return XS("mod.debug_menu.name");
}

// 0x63940
bool DebugMenu::isVisible() {
    return false;
}
