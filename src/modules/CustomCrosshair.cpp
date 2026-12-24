#include "CustomCrosshair.h"
#include <algorithm>
#include <cmath>
#include <cstdlib>
#include <cstring>
#include <format>
#include "../core/Memory.h"
#include "../core/Menu.h"
#include "../sdk/Game.h"

CustomCrosshair::CustomCrosshair() : Module(0, Category::Category0, XS("Renders a custom crosshair in place of the standard one")) {
    addBool(XS("Third person crosshair"), XS("Makes the crosshair visible in third person"), &thirdPersonCrosshair, false);
    addBool(XS("Custom crosshair"), XS("Use a custom image for the crosshair"), &customCrosshair, true);
    addBool(XS("Custom crosshair size"), XS(""), &customCrosshairSize, false, [this] { return customCrosshair; });
    addFloat(XS("Crosshair size"), XS("Size of the crosshair"), &crosshairSize, 16.0f, 1.0f, 128.0f, [this] { return customCrosshair && customCrosshairSize; });
    addButton(XS("Crosshair editor"), XS("Create a custom crosshair (saved crosshairs aren't affected directly, unless the current crosshair is loaded)"), [] { Menu::instance().openCrosshairEditor(); }, XS("Edit"));
    addBool(XS("Custom color"), XS(""), &customColor, false);
    addColor(XS("Color"), XS(""), &color, Color{1.0f, 1.0f, 1.0f, 0.5f}, [this] { return customColor; });
    addBool(XS("Hit helper"), XS("Helps targeting entities"), &hitHelper, false);
    addColor(XS("Hit helper color"), XS(""), &hitHelperColor, Color{1.0f, 0.0f, 0.0f, 0.5f}, [this] { return hitHelper; });
    current = new std::uint8_t[Bytes]{}; drawing = new std::uint8_t[Bytes]{};
}
CustomCrosshair::~CustomCrosshair() { delete[] current; delete[] drawing; }

// 0x3e2ca0
std::string CustomCrosshair::getName() {
    return XS("CustomCrosshair");
}

// 0x3e2e40
std::string CustomCrosshair::getTranslationKey() {
    return XS("mod.custom_crosshair.name");
}

// 0x3e2fd0
void CustomCrosshair::onEnable() {
    memory::backup(memory::address(0x3e3a80), std::span(savedCrosshair(), 1));
    lastThirdPerson = false;
    if (sdk::fileExists(XS("Crosshair/") + image)) return;
    sdk::log(std::format("Custom crosshair file not found: {}! Please add the file or a custom image and set it via .setcrosshair! Folder has been copied to your clipboard", image));
    sdk::setClipboard(XS("%localappdata%/OderSoClient/Images/Crosshair"));
}

// 0x3e3cd0
void CustomCrosshair::onDisable() {
    static const std::uint8_t original[] = {0x00};
    memory::patch(memory::address(0x3e3a80), original);
}

// 0x3e3d90
void CustomCrosshair::onFrame() {
    if (lastThirdPerson == thirdPersonCrosshair) return;
    lastThirdPerson = thirdPersonCrosshair;
    static const std::uint8_t original[] = {0x00}, jump[] = {0xEB};      // skips the "first person view" test
    if (thirdPersonCrosshair) memory::patch(memory::address(0x3e3a80), jump);
    else memory::patch(memory::address(0x3e3a80), original);
}

// 0x3e66b0
void CustomCrosshair::loadConfig(const Json& json) {
    Module::loadConfig(json);
    const std::string name = getDisplayName();
    if (!json.contains(name) || json.at(name).isNull()) return;
    const Json saved = json.at(name);
    if (saved.contains(XS("image")) && !saved.at(XS("image")).isNull()) image = saved.at(XS("image")).string();
}

// 0x3e6f00
void CustomCrosshair::saveConfig(Json& json) {
    Module::saveConfig(json);
    json[getDisplayName()][XS("image")] = image;
}

std::uint8_t* CustomCrosshair::savedCrosshair() {
    static std::uint8_t b = 0;
    return &b;
}

void CustomCrosshair::startEditing() {
    std::memcpy(drawing, current, Bytes);
    fromImage = false; waitRelease = true;
}
void CustomCrosshair::clearDrawing() { std::memset(drawing, 0, Bytes); }

// 0x3e5470
void CustomCrosshair::loadDrawing() {
    if (image.ends_with(XS(".gif"))) { sdk::log(std::format("{}GIF files aren't supported!", "§c")); return; }
    const std::string own = sdk::backend().configFolder + XS("Images\\Crosshair\\") + image;      // what this version saved comes first
    const std::string path = !sdk::backend().configFolder.empty() && sdk::backend().pathExists && sdk::backend().pathExists(own) ? own : sdk::backend().dataFolder + XS("Images\\Crosshair\\") + image;
    if (!sdk::pathExists(path)) { sdk::log(std::format("{}Image {} doesn't exist!", "§c", image)); return; }
    const auto file = sdk::backend().readImage ? sdk::backend().readImage(path) : std::nullopt;
    if (!file) return;                                      // the DLL then reads a null pointer
    if (file->width > 64 || file->height > 64) { sdk::log(std::format("{}Image must be 64x64 or smaller! {}", "§c", image)); return; }
    const int side = std::max(file->width, file->height);
    gridSize = side <= 16 ? 16 : side <= 32 ? 32 : 64;
    clearDrawing();
    for (int x = 0; x < file->width; ++x) for (int y = 0; y < file->height; ++y) std::memcpy(pixel(x, y), &file->pixels[static_cast<std::size_t>(y * file->width + x) * 4], 4);
    fromImage = true;
}

// 0x3e3e80
void CustomCrosshair::saveDrawing() {
    std::memcpy(current, drawing, Bytes);
    sdk::Image out{gridSize, gridSize, std::vector<std::uint8_t>(static_cast<std::size_t>(gridSize * gridSize) * 4)};
    for (int y = 0; y < gridSize; ++y) std::memcpy(&out.pixels[static_cast<std::size_t>(y * gridSize) * 4], current + y * Row, static_cast<std::size_t>(gridSize) * 4);
    const bool gif = image.ends_with(XS(".gif"));
    const std::string name = fromImage && !gif ? image : std::format("crosshair_{}.png", std::rand());
    if (!sdk::backend().writeImage || !sdk::backend().writeImage((sdk::backend().configFolder.empty() ? sdk::backend().dataFolder : sdk::backend().configFolder) + XS("Images\\Crosshair\\") + name, out)) {
        sdk::log(std::format("{}Failed to save crosshair: {}", "§c", name)); return;
    }
    image = name;
    if (fromImage && !gif) reload = true;
    fromImage = false;
    sdk::log(std::format("{}Saved and set crosshair as {}!", "§a", name));
}
