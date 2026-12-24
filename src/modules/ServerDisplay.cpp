#include "ServerDisplay.h"
#include <algorithm>
#include <cmath>
#include <format>
#include "../core/Memory.h"
#include "../sdk/Game.h"

ServerDisplay::ServerDisplay() : TextHudModule(0, Category::Category0, XS("Displays the server you're playing on")) {
    removeSuffix();
    addBool(XS("Port"), XS(""), &port, true);
}

// 0x1e4fc0
std::string ServerDisplay::getName() {
    return XS("ServerDisplay");
}

// 0x1e5130
std::string ServerDisplay::getTranslationKey() {
    return XS("mod.server_display.name");
}

// 0x1e52c0
void ServerDisplay::initPosition() {
    if (x != -1.0f || y != -1.0f) return;
    x = 2.0f;
    y = 85.0f;
}

// 0x1e5300
std::string ServerDisplay::getText() {
    std::string s = sdk::getServerName();
    if (s.empty()) s = XS("Local");
    else if (port) s += ":" + std::to_string(sdk::backend().serverPort);
    if (modTextType.selected == Prefix) s = std::format("Server: {}", s);
    return bracketed(std::move(s));
}
