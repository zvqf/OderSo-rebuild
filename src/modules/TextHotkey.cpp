#include "TextHotkey.h"
#include <algorithm>
#include <cmath>
#include <format>
#include "../core/Memory.h"
#include "../sdk/Game.h"

TextHotkey::TextHotkey() : Module(0, Category::Category3, XS("Sends messages, commands or client commands in chat!")) {
}

// 0x2192d0
std::string TextHotkey::getName() {
    return XS("TextHotkey");
}

// 0x219440
std::string TextHotkey::getTranslationKey() {
    return XS("mod.text_hotkey.name");
}

// 0x219d40
void TextHotkey::onKeyEvent(int k, bool down, bool* cancel) {
    if (!down || !sdk::isInGameScreen()) return;
    if (const auto it = hotkeys.find(k); it != hotkeys.end()) sdk::sendChatOrCommand(it->second);
}

// 0x219f40
void TextHotkey::loadConfig(const Json& json) {
    Module::loadConfig(json);
    hotkeys.clear();
    const std::string name = getDisplayName();
    if (!json.contains(name) || !json.at(name).contains(XS("keys"))) return;
    const Json keys = json.at(name).at(XS("keys"));
    if (!keys.isObject()) return;
    for (const auto& [k, text] : keys.object()) hotkeys[std::stoi(k)] = text.string();
}

// 0x21af60
void TextHotkey::saveConfig(Json& json) {
    Module::saveConfig(json);
    Json keys;                                              // reste null s'il n'y a aucun raccourci
    for (const auto& [k, text] : hotkeys) keys[std::to_string(k)] = text;
    json[getDisplayName()][XS("keys")] = keys;
}

// 0x219e30
void TextHotkey::onMouseEvent(int button, bool down, bool* cancel) {
    if (!down || !sdk::isInGameScreen()) return;
    if (const auto it = hotkeys.find(translateMouseButton(button) - 99); it != hotkeys.end()) {
        sdk::sendChatOrCommand(it->second);
        *cancel = true;
    }
}
