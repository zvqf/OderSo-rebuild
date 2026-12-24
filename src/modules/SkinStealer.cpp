#include "SkinStealer.h"
#include <algorithm>
#include <cmath>
#include <format>
#include "../core/Memory.h"
#include "../sdk/Game.h"
#include <algorithm>
#include <format>
#include <functional>

SkinStealer::SkinStealer() : Module(0, Category::Category3, XS("Steal skins or capes from other players or the texture(s) of regular entities")) {
    addKeybind(XS("Steal key"), XS("The key to press to steal a skin"), &stealKey, -98);
    addKeybind(XS("Clone key"), XS("The key to press to clone a skin without saving it"), &cloneKey, 0);
    addBool(XS("Self steal"), XS("Steals your own skin"), &selfSteal, false);
    addBool(XS("Skin"), XS("Steals skins"), &skin, true);
    addBool(XS("Cape"), XS("Steals capes"), &cape, true);
    addBool(XS("Geometry"), XS("Steals geometry"), &geometry, true);
    addBool(XS("Copy path"), XS("Copies the skin path to your clipboard after stealing"), &copyPath, true);
    addBool(XS("Clone"), XS("Sets your own skin to the stolen one"), &clone, false);
    addBool(XS("Ignore resource patch"), XS("Ignores the resource patch from the cloned skin"), &ignoreResourcePatch, false, [this] { return clone; });
    addBool(XS("Steal entity texture"), XS("Steals the texture(s) from regular entities"), &stealEntityTexture, true, [this] { return !selfSteal; });
}

// 0x1f8360
std::string SkinStealer::getName() {
    return XS("SkinStealer");
}

// 0x1f84c0
std::string SkinStealer::getTranslationKey() {
    return XS("mod.skin_stealer.name");
}

// 0x1f8650
void SkinStealer::onTick() {
    const auto& game = sdk::backend();
    if (!game.gameReady || !game.skinTarget) return;
    if (!sdk::isKeyDown(stealKey)) stealHeld = false;
    else if (!stealHeld) {
        const auto target = game.skinTarget(selfSteal);
        if (!target) return;
        stealHeld = true;
        if (target->player ? !stealSkin(*target) : !stealEntityTexture || !target->drawable || !stealTextures(*target)) return;
    }
    if (!sdk::isKeyDown(cloneKey)) cloneHeld = false;
    else if (!cloneHeld) {
        const auto target = game.skinTarget(false);
        if (!target || !target->player || target->nameTag.empty()) return;
        cloneHeld = true;
        if (target->name.empty()) return;
        if (game.wearSkin) game.wearSkin(target->skin, ignoreResourcePatch);
        sdk::log("§aCloned skin!");
    }
}

std::string SkinStealer::toPng(const sdk::Image& image) {
    std::string out("\x89PNG\r\n\x1a\n", 8);
    std::uint32_t crc = 0;
    const auto byte = [&](std::uint32_t v) {
        out += char(v);
        crc ^= v & 0xff;
        for (int i = 0; i < 8; ++i) crc = crc & 1 ? crc >> 1 ^ 0xEDB88320u : crc >> 1;
    };
    const auto big = [&](std::uint32_t v) { for (int shift = 24; shift >= 0; shift -= 8) byte(v >> shift); };
    const auto open = [&](std::uint32_t length, const char* name) { big(length); crc = ~0u; for (; *name; ++name) byte(std::uint8_t(*name)); };
    const auto close = [&] { big(~crc); };
    const std::uint32_t row = std::uint32_t(image.width) * 4 + 1;   // a filter byte, then the pixels
    open(13, "IHDR");
    big(image.width);
    big(image.height);
    for (int v : {8, 6, 0, 0, 0}) byte(v);
    close();
    open((row + 5) * image.height + 6, "IDAT");
    byte(0x78);
    byte(0x01);
    std::uint32_t a = 1, b = 0;
    for (int y = 0; y < image.height; ++y) {
        byte(y == image.height - 1);                            // one uncompressed block per line
        byte(row);
        byte(row >> 8);
        byte(~row);
        byte(~row >> 8);
        byte(0);
        b = (b + a) % 65521;
        for (std::uint32_t x = 0; x + 1 < row; ++x) {
            const std::uint8_t v = image.pixels[std::size_t(y) * (row - 1) + x];
            byte(v);
            a = (a + v) % 65521;
            b = (b + a) % 65521;
        }
    }
    big(b << 16 | a);
    close();
    open(0, "IEND");
    close();
    return out;
}

std::string SkinStealer::freeSuffix(const std::function<bool(const std::string& suffix)>& taken) {
    std::string suffix;
    for (int n = 2; taken(suffix); ++n) suffix = std::format(" ({})", n);
    return suffix;
}

bool SkinStealer::stealTextures(const sdk::SkinTarget& from) {
    std::vector<std::string> textures;
    for (const auto& t : from.textures)
        if (std::find(textures.begin(), textures.end(), t) == textures.end()) textures.push_back(t);
    if (textures.empty()) { sdk::log("§cCouldn't find textures"); return false; }
    const auto& game = sdk::backend();
    const std::string folder = game.dataFolder + "Skins\\Entities\\";
    if (game.createFolder) game.createFolder(folder);
    if (from.shortName.empty()) return false;
    const std::string name = from.space + "\\" + from.shortName;
    const std::string suffix = freeSuffix([&](const std::string& s) { return sdk::pathExists(folder + name + s); });
    if (game.createFolder) game.createFolder(folder + name + suffix + "\\");
    for (const auto& texture : textures)
        for (const char* extension : {".tga", ".png", ".jpg", ".jpeg", ".hdr", ".ktx"}) {
            const auto content = game.readPackFile ? game.readPackFile(texture + extension) : std::nullopt;
            if (!content || content->size() < 10) continue;
            if (game.writeFile) game.writeFile(folder + name + suffix + "\\" + texture.substr(texture.rfind('/') + 1) + extension, *content, true);
            break;
        }
    sdk::log(std::format("§aCopied textures to {}/{}{}", from.space, from.shortName, suffix));
    if (copyPath) {
        sdk::setClipboard("%localappdata%\\OderSoClient\\Skins\\Entities\\" + name + suffix);
        sdk::log("§aThe path to stolen entity textures has been copied to your clipboard");
    }
    return true;
}

bool SkinStealer::stealSkin(const sdk::SkinTarget& from) {
    if (from.name.empty()) return false;
    const auto& game = sdk::backend();
    const std::string folder = game.dataFolder + "Skins\\";
    if (game.createFolder) game.createFolder(folder);
    std::string name = sdk::withoutFormat(from.name);
    std::replace(name.begin(), name.end(), ' ', '_');
    const auto path = [&](const char* what, const std::string& suffix, const char* extension) { return folder + name + what + suffix + extension; };
    const std::string suffix = freeSuffix([&](const std::string& s) {
        return sdk::pathExists(path("-Skin", s, ".png")) || sdk::pathExists(path("-Cape", s, ".png")) || sdk::pathExists(path("-Geo", s, s.empty() ? ".jon" : ".json"));   // ".jon": original typo
    });
    const auto write = [&](const std::string& to, const std::string& content, bool binary) { return game.writeFile && game.writeFile(to, content, binary); };
    if (skin) {
        if (write(path("-Skin", suffix, ".png"), toPng(from.skin.picture), true)) sdk::log(std::format("§aSuccessfully stolen skin from {}!", name));
        else sdk::log("§cFailed to open skin file");
    }
    if (cape && from.skin.cape.width && from.skin.cape.height) {
        if (write(path("-Cape", suffix, ".png"), toPng(from.skin.cape), true)) sdk::log(std::format("§aSuccessfully stolen cape from {}!", name));
        else sdk::log("§cFailed to open cape file");
    }
    if (geometry) {
        if (from.skin.geometry) {
            write(path("-Geo", suffix, ".json"), *from.skin.geometry, false);
            sdk::log(std::format("§aSuccessfully stolen geometry from {}!", name));
        } else sdk::log("§cSkin doesn't have a geometry!");
    }
    if (clone) {
        if (game.wearSkin) game.wearSkin(from.skin, ignoreResourcePatch);
        sdk::log("§aCloned skin!");
    }
    if (copyPath && (skin || cape || geometry)) {
        sdk::setClipboard("%localappdata%\\OderSoClient\\Skins");
        sdk::log("§aThe path to stolen skins has been copied to your clipboard");
    }
    return true;
}
