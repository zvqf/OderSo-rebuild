#include "CinematicCamera.h"
#include <algorithm>
#include <cmath>
#include <format>
#include "../core/Memory.h"
#include "../sdk/Game.h"

CinematicCamera::CinematicCamera() : Module(0, Category::Category0, XS("Smooths camera movement")) {
    addFloat(XS("Sensitivity multiplier"), XS(""), &sensitivityMultiplier, 1.0f, 0.10000000149011612f, 5.0f);
}

// 0x3a62b0
std::string CinematicCamera::getName() {
    return XS("CinematicCamera");
}

// 0x3a6450
std::string CinematicCamera::getTranslationKey() {
    return XS("mod.cinematic_camera.name");
}
