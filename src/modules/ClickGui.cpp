#include "ClickGui.h"
#include <algorithm>
#include <cmath>
#include <format>
#include "../core/Memory.h"
#include "../sdk/Game.h"
#include "../core/Config.h"
#include "../core/GlobalSettings.h"

ClickGui::ClickGui() : Module(76, Category::Category4, XS("The clickgui - toggle everything just by clicking on it!")) {
    removeSetting(XS("enabled"));
    addBool(XS("Show Tooltips"), XS("Shows this"), &showTooltips, true);
    category_.add(XS("General GUI"), 0).add(XS("Background"), 1).add(XS("Modules"), 2).add(XS("Configs"), 3).add(XS("Settings"), 4).add(XS("Buttons"), 5).add(XS("ClickGUI"), 6).add(XS(" "), 7);
    addEnum(XS("Category"), XS("What category of settings to change"), &category_, 7);
    addColor(XS("Accent color"), XS(""), &accentColor, Color{1.0f, 1.0f, 1.0f, 0.15000000596046448f}, [this] { return category_.selected == 0; });
    addColor(XS("Accent outline color"), XS(""), &accentOutlineColor, Color{1.0f, 1.0f, 1.0f, 0.44999998807907104f}, [this] { return category_.selected == 0; });
    addFloat(XS("Accent hover opacity"), XS(""), &accentHoverOpacity, 0.3499999940395355f, 0.0f, 1.0f, [this] { return category_.selected == 0; });
    addFloat(XS("GUI width"), XS("Width of the ClickGui relative to the game window"), &guiWidth, 0.75f, 0.550000011920929f, 1.0f, [this] { return category_.selected == 0; });
    addFloat(XS("GUI height"), XS("Height of the ClickGui relative to the game window"), &guiHeight, 0.75f, 0.550000011920929f, 1.0f, [this] { return category_.selected == 0; });
    addFloat(XS("Module sect. top"), XS("How far down the module section starts"), &moduleSectTop, 0.10000000149011612f, 0.05000000074505806f, 0.3499999940395355f, [this] { return category_.selected == 0; });
    addFloat(XS("Module sect. left"), XS("How far right the module section starts"), &moduleSectLeft, 0.20000000298023224f, 0.05000000074505806f, 0.5f, [this] { return category_.selected == 0; });
    addFloat(XS("Rounding radius"), XS("Roundness of GUI corners"), &roundingRadius, 8.399999618530273f, 0.0f, 15.0f, [this] { return category_.selected == 0; });
    addFloat(XS("Rounding smoothness"), XS("Smoothness of GUI corners (lower = smoother)"), &roundingSmoothness, 10.0f, 0.5f, 20.0f, [this] { return category_.selected == 0; });
    addFloat(XS("Rounding outline size"), XS("Outline size of GUI corners"), &roundingOutlineSize, 1.0f, 0.0f, 2.0f, [this] { return category_.selected == 0; });
    addBool(XS("Custom background"), XS("Renders a custom background image. The background will get resized to the GUI size"), &customBackground, false, [this] { return category_.selected == 1; });
    addBool(XS("Use GIF"), XS("Uses an animated GIF instead of a static image"), &useGIF, false, [this] { return customBackground && category_.selected == 1; });
    addFloat(XS("Background opacity"), XS(""), &backgroundOpacity, 0.5f, 0.0f, 1.0f, [this] { return customBackground && category_.selected == 1; });
    addColor(XS("BG color"), XS(""), &bgColor, Color{0.0f, 0.0f, 0.0f, 0.6499999761581421f}, [this] { return !customBackground && category_.selected == 1; });
    addColor(XS("BG outline color"), XS(""), &bgOutlineColor, Color{0.0f, 0.0f, 0.0f, 0.8500000238418579f}, [this] { return !customBackground && category_.selected == 1; });
    addColor(XS("Light backdrop color"), XS(""), &lightBackdropColor, Color{0.75f, 0.75f, 0.75f, 0.25f}, [this] { return category_.selected == 1; });
    addColor(XS("Dark backdrop color"), XS(""), &darkBackdropColor, Color{0.25f, 0.25f, 0.25f, 0.75f}, [this] { return category_.selected == 1; });
    addBool(XS("Enabled modules on top"), XS("Shows enabled modules first"), &enabledModulesOnTop, false, [this] { return category_.selected == 2; });
    addBool(XS("Keep search text"), XS("Keeps the text in the searchbar when switch mod menu sections"), &keepSearchText, true, [this] { return category_.selected == 2; });
    addBool(XS("Override accent "), XS("Set a different color for modules"), &overrideAccent, false, [this] { return category_.selected == 2; });
    addColor(XS("Module color"), XS(""), &moduleColor, Color{1.0f, 1.0f, 1.0f, 0.15000000596046448f}, [this] { return category_.selected == 2 && overrideAccent; });
    addColor(XS("Module outline color"), XS(""), &moduleOutlineColor, Color{1.0f, 1.0f, 1.0f, 0.44999998807907104f}, [this] { return category_.selected == 2 && overrideAccent; });
    addFloat(XS("Module hover opacity"), XS(""), &moduleHoverOpacity, 0.3499999940395355f, 0.0f, 1.0f, [this] { return category_.selected == 2 && overrideAccent; });
    addInt(XS("Modules per row"), XS("Number of modules shown in one row"), &modulesPerRow, 4, 2, 10, [this] { return category_.selected == 2; });
    addInt(XS("Modules per col"), XS("Number of modules shown in one column"), &modulesPerCol, 3, 2, 10, [this] { return category_.selected == 2; });
    addFloat(XS("Padding"), XS("Space between each module"), &padding, 10.0f, 0.0f, 20.0f, [this] { return category_.selected == 2; });
    addFloat(XS("Corner radius"), XS("Roundness of module corners"), &cornerRadius, 4.199999809265137f, 0.0f, 10.0f, [this] { return category_.selected == 2; });
    addBool(XS("Override accent  "), XS("Set a different color for configs"), &overrideAccent2, false, [this] { return category_.selected == 3; });
    addColor(XS("Config color"), XS(""), &configColor, Color{1.0f, 1.0f, 1.0f, 0.15000000596046448f}, [this] { return category_.selected == 3 && overrideAccent2; });
    addColor(XS("Config outline color"), XS(""), &configOutlineColor, Color{1.0f, 1.0f, 1.0f, 0.44999998807907104f}, [this] { return category_.selected == 3 && overrideAccent2; });
    addFloat(XS("Config hover opacity"), XS(""), &configHoverOpacity, 0.3499999940395355f, 0.0f, 1.0f, [this] { return category_.selected == 3 && overrideAccent2; });
    addInt(XS("Configs per row"), XS("Number of configs shown in one row"), &configsPerRow, 5, 2, 10, [this] { return category_.selected == 3; });
    addInt(XS("Configs per col"), XS("Number of configs shown in one column"), &configsPerCol, 4, 2, 10, [this] { return category_.selected == 3; });
    addFloat(XS("Padding "), XS("Space between each config"), &padding2, 10.0f, 0.0f, 20.0f, [this] { return category_.selected == 3; });
    addFloat(XS("Corner roundness"), XS("Roundness of config corners"), &cornerRoundness, 4.199999809265137f, 0.0f, 10.0f, [this] { return category_.selected == 3; });
    addBool(XS("Override accent   "), XS("Set a different color for the settings background"), &overrideAccent3, false, [this] { return category_.selected == 4; });
    addColor(XS("Settings BG color"), XS(""), &settingsBGColor, Color{1.0f, 1.0f, 1.0f, 0.15000000596046448f}, [this] { return category_.selected == 4 && overrideAccent3; });
    addColor(XS("Settings BG outline color"), XS(""), &settingsBGOutlineColor, Color{1.0f, 1.0f, 1.0f, 0.44999998807907104f}, [this] { return category_.selected == 4 && overrideAccent3; });
    addFloat(XS("Corner rounding"), XS("Roundness of settings background corners"), &cornerRounding, 3.4000000953674316f, 0.0f, 15.0f, [this] { return category_.selected == 4; });
    addBool(XS("Override accent"), XS("Set a different color for buttons (tabs on left, back, exit, etc)"), &overrideAccent4, false, [this] { return category_.selected == 5; });
    addColor(XS("Button color"), XS(""), &buttonColor, Color{1.0f, 1.0f, 1.0f, 0.15000000596046448f}, [this] { return category_.selected == 5 && overrideAccent4; });
    addColor(XS("Button outline color"), XS(""), &buttonOutlineColor, Color{1.0f, 1.0f, 1.0f, 0.44999998807907104f}, [this] { return category_.selected == 5 && overrideAccent4; });
    addFloat(XS("Button hover opacity"), XS(""), &buttonHoverOpacity, 0.3499999940395355f, 0.0f, 1.0f, [this] { return category_.selected == 5 && overrideAccent4; });
    addColor(XS("Enabled button col"), XS(""), &enabledButtonCol, Color{0.25f, 0.8999999761581421f, 0.25f, 1.0f}, [this] { return category_.selected == 5; });
    addColor(XS("Disabled button col"), XS(""), &disabledButtonCol, Color{0.8999999761581421f, 0.25f, 0.25f, 1.0f}, [this] { return category_.selected == 5; });
    addColor(XS("Blocked button col"), XS(""), &blockedButtonCol, Color{0.5f, 0.5f, 0.5f, 1.0f}, [this] { return category_.selected == 5; });
    addFloat(XS("Hover brightness"), XS("How bright the toggle buttons get when you hover over them (<1 darker, >1 brighter)"), &hoverBrightness, 1.100000023841858f, 0.0f, 2.0f, [this] { return category_.selected == 5; });
    addFloat(XS("Roundness radius"), XS("Roundness of buttons corners"), &roundnessRadius, 4.199999809265137f, 0.0f, 10.0f, [this] { return category_.selected == 5; });
    addBool(XS("Disable on move"), XS("Disables the clickgui when moving"), &disableOnMove, false, [this] { return category_.selected == 6; });
    addBool(XS("Disable on damage"), XS("Disables the clickgui when taking damage"), &disableOnDamage, false, [this] { return category_.selected == 6; });
    addBool(XS("Display new"), XS("Displays NEW for recently added modules/settings"), &displayNew, true, [this] { return category_.selected == 6; });
    addBool(XS("Open animation"), XS("Plays a slight animation when opening the clickgui"), &openAnimation, true, [this] { return category_.selected == 6; });
    addInt(XS("Module move speed"), XS("How many pixels a module should move in HUD Editor when pressing an error key"), &moduleMoveSpeed, 1, 1, 10, [this] { return category_.selected == 6; });
}

// 0x3bc060
std::string ClickGui::getName() {
    return XS("ClickGui");
}

// 0x3bc1b0
std::string ClickGui::getTranslationKey() {
    return XS("mod.click_gui.name");
}

// 0x3bd710
void ClickGui::onTick() {
    if (disableOnDamage && sdk::getLocalPlayer() && sdk::backend().hurtTime != 0 && enabled) disable();
}

// 0x3bc340
void ClickGui::onEnable() {
    progress0 = progress1 = progress2 = 0;
    opening = true;
    if (sdk::backend().releaseMouse) sdk::backend().releaseMouse();
    if (customBackground && !backgroundWarned && !sdk::fileExists(useGIF ? XS("background.gif") : XS("background.png"))) {
        backgroundWarned = true;                               // only once
        sdk::log(useGIF ? "Background GIF file not found! Place your desired background as background.gif in the directory copied to your clipboard. Press Win + R and paste the text, then press enter"
                        : "Background file not found! Place your desired background as background.png in the directory copied to your clipboard. Press Win + R and paste the text, then press enter");
        sdk::setClipboard(XS("%localappdata%/OderSoClient/Images"));
    }
    if (sdk::backend().device != sdk::InputDevice::KeyboardMouse) return;
    // otherwise the player would keep walking while the menu is open
    for (const sdk::GameKey k : {sdk::KeyJump, sdk::KeySprint, sdk::KeySneak, sdk::KeyForward, sdk::KeyBack, sdk::KeyLeft, sdk::KeyRight})
        if (sdk::backend().gameKeyHeld && sdk::backend().gameKeyHeld(k)) sdk::backend().sendKey(sdk::getGameKey(k), false);
}

// 0x3bd4c0
void ClickGui::onDisable() {
    if (sdk::screenName() != XS("hud_screen")) return;
    if (sdk::backend().grabMouse) sdk::backend().grabMouse();   // 0x164a40
    if (globals().autoSave) Config::instance().save(false);     // 0x448c60
}

// 0x3bdc70
void ClickGui::loadConfig(const Json& json) {
    Module::loadConfig(json);
    if (key == 0) key = 0x4C;                               // L: the menu always keeps a key
}
