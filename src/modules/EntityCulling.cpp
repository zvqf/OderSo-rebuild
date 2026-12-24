#include "EntityCulling.h"
#include <algorithm>
#include <cmath>
#include <format>
#include "../core/Memory.h"
#include "../sdk/Game.h"

EntityCulling::EntityCulling() : Module(0, Category::Category4, XS("Stops entities that aren't visible to the player from being rendered (may be inaccurate)")) {
    addBool(XS("Ignore players"), XS("Ignores players"), &ignorePlayers, true);
    addBool(XS("Check feet"), XS("Checks the feet position of an entity"), &checkFeet, true);
    addBool(XS("Check head"), XS("Checks the head position of an entity"), &checkHead, true);
    addFloat(XS("Minimum distance"), XS("Minimum distance to an entity to check if it should be culled"), &minimumDistance, 10.0f, 0.0f, 25.0f);
    addFloat(XS("Max hitbox width"), XS("If a hitbox is wider than this value, the entity won't get culled"), &maxHitboxWidth, 5.0f, 0.10000000149011612f, 20.0f);
    addFloat(XS("Max hitbox height"), XS("If a hitbox is higher than this value, the entity won't get culled"), &maxHitboxHeight, 5.0f, 0.10000000149011612f, 20.0f);
    addFloat(XS("Max hitbox length"), XS("If a hitbox is longer than this value, the entity won't get culled"), &maxHitboxLength, 5.0f, 0.10000000149011612f, 20.0f);
}

// 0x2bfdb0
std::string EntityCulling::getName() {
    return XS("EntityCulling");
}

// 0x2bff20
std::string EntityCulling::getTranslationKey() {
    return XS("mod.entity_culling.name");
}
