#include "MessageLogger.h"
#include <algorithm>
#include <cmath>
#include <format>
#include "../core/Memory.h"
#include "../sdk/Game.h"

MessageLogger::MessageLogger() : Module(0, Category::Category3, XS("Logs all chat messages and writes them into a file")) {
}

// 0x25fc20
std::string MessageLogger::getName() {
    return XS("MessageLogger");
}

// 0x25fd90
std::string MessageLogger::getTranslationKey() {
    return XS("mod.message_logger.name");
}
