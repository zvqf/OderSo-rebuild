#include "Nick.h"
#include <algorithm>
#include <cmath>
#include <format>
#include "../core/Memory.h"
#include "../sdk/Game.h"

Nick::Nick() : Module(0, Category::Category3, XS("Changes your name CLIENT SIDE to Nicked or what you input using .nick")) {
}

// 0x27c040
std::string Nick::getName() {
    return XS("Nick");
}

// 0x27c180
std::string Nick::getTranslationKey() {
    return XS("mod.nick.name");
}

// 0x27c2f0
void Nick::onEnable() {
    if (!sdk::backend().skinPlayerName.empty()) return;
    sdk::log(std::format("{}An internal error occurred and Nick cannot be used. Do not report this, Minecraft be having it's moment", XS("§c")));
}

// 0x27c7f0
void Nick::loadConfig(const Json& json) {
    Module::loadConfig(json);
    const std::string name = getDisplayName();
    if (!json.contains(name) || json.at(name).isNull()) return;
    const Json saved = json.at(name);
    if (saved.contains(XS("nickname")) && !saved.at(XS("nickname")).isNull()) nickname = std::regex_replace(saved.at(XS("nickname")).string(), std::regex("§r"), "§r§o");   // the nickname stays in italics
}

// 0x27d5d0
void Nick::saveConfig(Json& json) {
    Module::saveConfig(json);
    json[getDisplayName()][XS("nickname")] = nickname;
}
