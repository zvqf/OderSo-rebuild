#include "DeathLogger.h"
#include <algorithm>
#include <cmath>
#include <format>
#include "../core/Memory.h"
#include "../sdk/Game.h"
#include "../core/ModuleManager.h"
#include "Waypoints.h"

DeathLogger::DeathLogger() : Module(0, Category::Category2, XS("Logs where you died in chat")) {
    addBool(XS("Create Waypoint"), XS("Creates a Waypoint after dying"), &createWaypoint, false);
}

// 0x3f4810
std::string DeathLogger::getName() {
    return XS("DeathLogger");
}

// 0x3f4970
std::string DeathLogger::getTranslationKey() {
    return XS("mod.death_logger.name");
}

// 0x3f4b10
void DeathLogger::onTick() {
    if (!sdk::getLocalPlayer()) return;
    if (_unk80 && sdk::backend().deathTime != 0) return;     // death already announced
    _unk80 = 0;
    if (sdk::backend().deathTime <= 0) return;
    _unk80 = 1;
    const auto& death = sdk::backend().deathPosition;        // 0x192170
    if (!death) return;
    sdk::log(std::format("{}You died at X: {} Y: {} Z: {}", XS("§b"), death->x, death->y, death->z));
    if (!createWaypoint) return;
    auto* list = dynamic_cast<Waypoints*>(ModuleManager::instance->find("Waypoints"));
    if (!list) return;
    std::string name = XS("Death_#1");
    for (int i = 2; list->waypoints.contains(name); ++i) name = XS("Death_#") + std::to_string(i);
    list->add(name, {float(death->x) + 0.5f, float(death->y) + 0.5f, float(death->z) + 0.5f}, sdk::backend().dimension, {1, 1, 1, 1}, sdk::getWorldName());
    sdk::log(std::format("{}Added death waypoint as {}", XS("§a"), name));
}

// 0x3f4b00
void DeathLogger::onEnable() {
    _unk80 = 0;
}
