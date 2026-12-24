#include "Chat.h"
#include <algorithm>
#include <cmath>
#include <format>
#include "../core/Memory.h"
#include "../sdk/Game.h"

Chat::Chat() : HudModule(0, Category::Category0, XS("Modifies the chat")) {
    addBool(XS("Disable"), XS("Disables the chat from being rendered"), &disable_, false);
    addBool(XS("No background"), XS("Removes the background from chat messages"), &noBackground, false, [this] { return !disable_; });
    addBool(XS("Move"), XS("Makes the chat movable"), &move, true, [this] { return !disable_; });
    addBool(XS("Chat heads"), XS("Shows the head of the player in front of their messages"), &chatHeads, false, [this] { return !disable_; }, true);
    addBool(XS("Isometric heads"), XS("Displays the heads in an isometric view"), &isometricHeads, false, [this] { return chatHeads && !disable_; }, true);
    addFloat(XS("Scale"), XS("Size of the chat"), &scale, 1.0f, 0.5f, 2.0f, [this] { return !disable_; });
    addInt(XS("Max width"), XS("Maximum width of the chat"), &maxWidth, 40, 10, 100, [this] { return !disable_; });
    addInt(XS("Max height"), XS("Maximum height of the chat"), &maxHeight, 50, 10, 100, [this] { return !disable_; });
}

// 0x39fba0
std::string Chat::getName() {
    return XS("Chat");
}

// 0x39fce0
std::string Chat::getTranslationKey() {
    return XS("mod.chat.name");
}

// 0x39fe50
void Chat::onDisable() {
    sdk::backend().chatHeads = false;
    if (sdk::getLocalPlayer()) {
        if (control) {
            if (sdk::backend().alignChatStack) sdk::backend().alignChatStack(true);
            sdk::setControlScale(*control, 1.0f);
            lastScale = 1.0f;
            relayoutIn = 2;
        }
        if (moved && control) sdk::setControlPosition(*control, originalPosition);
    }
    found = moved = headsShown = false;
    control = nullptr;
}

// 0x3a05c0
void Chat::onFrame() {
    sdk::backend().chatHeads = chatHeads;                    // 0x142b70
    sdk::backend().isometricHeads = isometricHeads;        // global 0x976151
    VanillaElement e = element();
    if (!e.acquire(XS("chat_panel"))) return;
    if (sdk::backend().alignChatStack) sdk::backend().alignChatStack(false);   // 0x3a0120: anchor of "chat_stack"
    if (scale != lastScale) {
        sdk::setControlScale(*control, scale);
        lastScale = scale;
        relayoutIn = 1;
    } else if (relayoutIn > 0 && --relayoutIn == 0) sdk::relayoutControl(*control);   // 0x3a1310
    followVanilla(e, move);
}

// 0x1a4430
void Chat::vf16(void* ctx) {
    found = moved = false;
    control = nullptr;
}

// 0x3a1550
void Chat::renderInEditor(bool selected) {
    drawEditorLabel(XS("Chat"), elementSize, selected);
}

// 0x3a18f0
Vec2 Chat::getSize() {
    return labelSize(XS("Chat"), elementSize);
}

HudModule::VanillaElement Chat::element() {
    return {found, moved, wasMoving, control, originalPosition, elementSize, lastPosition};
}
