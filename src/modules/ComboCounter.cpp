#include "ComboCounter.h"
#include <algorithm>
#include <cmath>
#include <format>
#include "../core/Memory.h"
#include "../sdk/Game.h"

ComboCounter::ComboCounter() : TextHudModule(0, Category::Category0, XS("Displays your combo")) {
}

// 0x3ca500
std::string ComboCounter::getName() {
    return XS("ComboCounter");
}

// 0x3ca660
std::string ComboCounter::getTranslationKey() {
    return XS("mod.combo_counter.name");
}

// 0x3ca810
void ComboCounter::onTick() {
    if (!sdk::getLocalPlayer()) return;
    if (sdk::backend().hurtTime > 0) combo = 0;
    if (sdk::clockMillis() - lastHitTime >= 3000) { combo = 0; lastTarget = 0; }
}

// 0x3ca7f0
void ComboCounter::onEnable() {
    combo = 0;
    _unk14C = false;
    lastHitTime = 0;
    lastTarget = 0;
}

// 0x3ca940
void ComboCounter::onReceivePacket(void* packet, bool* cancel) {
    // ActorEvent (0x1B), event 2 = hurt, on the last target hit
    if (sdk::getPacketId(packet) == 0x1B && waitingForHit && sdk::at<std::uint8_t>(packet, 0x38) == 2 &&
        sdk::at<std::int64_t>(packet, 0x30) == lastTarget) {
        ++combo;
        waitingForHit = false;
    }
}

// 0x3ca990
void ComboCounter::onAttack(void* target) {
    const std::int64_t id = sdk::getRuntimeId(target);       // composant ActorUniqueID
    if (id != lastTarget) combo = 0;
    lastTarget = id;
    lastHitTime = sdk::clockMillis();
    waitingForHit = true;
}

// 0x3caaf0
void ComboCounter::initPosition() {
    if (x != -1.0f || y != -1.0f) return;
    x = 225.0f;
    y = 11.5f;
    anchor.selected = 3;
}

// 0x3cad30
std::string ComboCounter::getText() {
    std::string s;
    switch (modTextType.selected) {
        case Prefix: s = std::format("Combo: {}", combo); break;
        case Suffix: s = std::format("{} combos", combo); break;
        default: s = std::format("{}", combo); break;
    }
    return bracketed(std::move(s));
}
