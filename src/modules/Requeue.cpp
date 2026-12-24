#include "Requeue.h"
#include <algorithm>
#include <cmath>
#include <format>
#include "../core/Memory.h"
#include "../sdk/Game.h"
#include "../core/ModuleManager.h"
#include "HiveUtils.h"

Requeue::Requeue() : Module(0, Category::Category3, XS("Requeues once, uses settings from HiveUtils")) {
}

// 0x1b46d0
std::string Requeue::getName() {
    return XS("Requeue");
}

// 0x1b4820
std::string Requeue::getTranslationKey() {
    return XS("mod.requeue.name");
}

// 0x1b49c0
void Requeue::onEnable() {
    if (sdk::getLocalPlayer())
        if (auto* hive = dynamic_cast<HiveUtils*>(ModuleManager::instance->find("HiveUtils"))) hive->requeueGame(!sdk::backend().hiveLastQueue.empty());
    if (enabled) disable();                                 // "button" module: it turns itself off right away
}
