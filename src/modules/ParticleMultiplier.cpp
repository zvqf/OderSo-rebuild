#include "ParticleMultiplier.h"
#include <algorithm>
#include <cmath>
#include <format>
#include "../core/Memory.h"
#include "../sdk/Game.h"

ParticleMultiplier::ParticleMultiplier() : Module(0, Category::Category3, XS("Multiplies crit particles")) {
    addInt(XS("Multiplier"), XS(""), &multiplier, 5, 0, 50);
}

// 0x294f30
std::string ParticleMultiplier::getName() {
    return XS("ParticleMultiplier");
}

// 0x2950c0
std::string ParticleMultiplier::getTranslationKey() {
    return XS("mod.particle_multiplier.name");
}
