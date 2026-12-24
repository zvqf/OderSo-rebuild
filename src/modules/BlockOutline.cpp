#include "BlockOutline.h"
#include <algorithm>
#include <cmath>
#include <format>
#include "../core/Memory.h"
#include "../sdk/Game.h"

BlockOutline::BlockOutline() : Module(0, Category::Category0, XS("Replaces the block outline color")) {
    addBool(XS("Show through blocks"), XS(""), &showThroughBlocks, false);
    addBool(XS("Rainbow"), XS("Rainbow colors"), &rainbow, false);
    addBool(XS("Outline"), XS(""), &outline, true);
    addColor(XS("Outline color"), XS(""), &outlineColor, Color{1.0f, 1.0f, 1.0f, -1.0f}, [this] { return !rainbow && outline; });
    addFloat(XS("Outline opacity"), XS(""), &outlineOpacity, 1.0f, 0.0f, 1.0f, [this] { return outline; });
    addFloat(XS("Outline size"), XS(""), &outlineSize, 0.0f, 0.0f, 0.25f, [this] { return outline; });
    addBool(XS("Overlay"), XS(""), &overlay, true);
    addColor(XS("Overlay color"), XS(""), &overlayColor, Color{1.0f, 1.0f, 1.0f, -1.0f}, [this] { return !rainbow && overlay; });
    addFloat(XS("Overlay opacity"), XS(""), &overlayOpacity, 0.75f, 0.0f, 1.0f, [this] { return overlay; });
}

// 0x4d54b0
std::string BlockOutline::getName() {
    return XS("BlockOutline");
}

// 0x4d5610
std::string BlockOutline::getTranslationKey() {
    return XS("mod.block_outline.name");
}

// 0x4d57c0
void BlockOutline::onTick() {
    if (outlineSize == lastOutlineSize) return;
    lastOutlineSize = outlineSize;
    dirty = true;
}

// 0x4d57a0
void BlockOutline::onEnable() {
    lastOutlineSize = outlineSize;
    dirty = true;
}
