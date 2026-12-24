#include "NullMovement.h"
#include <algorithm>
#include <cmath>
#include <format>
#include "../core/Memory.h"
#include "../sdk/Game.h"

NullMovement::NullMovement() : Module(0, Category::Category1, XS("Makes you move in the direction of the latest movement key pressed when holding both")) {
    addBool(XS("Ignore second"), XS("Ignores inputs from the latest pressed key"), &ignoreSecond, false);
    addBool(XS("Forward/Backward"), XS("Movement nullifier for forward and backward movement"), &forwardBackward, false);
    addBool(XS("Left/Right"), XS("Movement nullifier for left and right movement"), &leftRight, true);
}

// 0x28ae80
std::string NullMovement::getName() {
    return XS("NullMovement");
}

// 0x28afe0
std::string NullMovement::getTranslationKey() {
    return XS("mod.null_movement.name");
}
