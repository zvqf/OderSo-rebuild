#include "ShulkerPreview.h"
#include <algorithm>
#include <cmath>
#include <format>
#include "../core/Memory.h"
#include "../sdk/Game.h"
#include <map>

ShulkerPreview::ShulkerPreview() : Module(0, Category::Category0, XS("Displays contents of a shulker box when hovered")) {
    addBool(XS("Show shulker name"), XS(""), &showShulkerName, true);
    addBool(XS("Show original tooltip"), XS(""), &showOriginalTooltip, false);
    addBool(XS("Color"), XS("Sets the shulker background color to the color of the shulker box"), &color, true);
    addBool(XS("Color slots"), XS("Sets the shulker slots color to the color of the shulker box"), &colorSlots, true);
    backgroundColor.add(XS("Undyed"), 0).add(XS("Black"), 1).add(XS("Blue"), 2).add(XS("Brown"), 3).add(XS("Cyan"), 4).add(XS("Gray"), 5).add(XS("Green"), 6).add(XS("Light blue"), 7).add(XS("Light gray"), 8).add(XS("Lime"), 9).add(XS("Magenta"), 10).add(XS("Orange"), 11).add(XS("Pink"), 12).add(XS("Purple"), 13).add(XS("Red"), 14).add(XS("White"), 15).add(XS("Yellow"), 16);
    addEnum(XS("Background color"), XS("Color of the shulker background"), &backgroundColor, 15, [this] { return !color; });
    slotColor.add(XS("Undyed"), 0).add(XS("Black"), 1).add(XS("Blue"), 2).add(XS("Brown"), 3).add(XS("Cyan"), 4).add(XS("Gray"), 5).add(XS("Green"), 6).add(XS("Light blue"), 7).add(XS("Light gray"), 8).add(XS("Lime"), 9).add(XS("Magenta"), 10).add(XS("Orange"), 11).add(XS("Pink"), 12).add(XS("Purple"), 13).add(XS("Red"), 14).add(XS("White"), 15).add(XS("Yellow"), 16);
    addEnum(XS("Slot color"), XS("Color of the shulker slots"), &slotColor, 15, [this] { return !colorSlots; });
    addBool(XS("Hold key"), XS("The preview will only show if a certain key is held"), &holdKey, false);
    addKeybind(XS("Keycode"), XS("The key to hold"), &keycode, 0, [this] { return holdKey; });
}

// 0x1effa0
std::string ShulkerPreview::getName() {
    return XS("ShulkerPreview");
}

// 0x1f0110
std::string ShulkerPreview::getTranslationKey() {
    return XS("mod.shulker_preview.name");
}

// 0x1f02a0
void ShulkerPreview::onEnable() {
    hoveredSlot = -1;
    shown = false;
}

// 0x1f2d60
void ShulkerPreview::onFrame() {
    if (sdk::screenName() == XS("hud_screen")) shown = false;
}

// 0x1f2f90
void ShulkerPreview::onTooltip(void* a, void* b) {
    const sdk::HoveredItem& hover = sdk::backend().hovered;
    if (hover.slot == hoveredSlot) return;
    hoveredSlot = hover.slot;
    if (!hover.item || hover.item->name.find(XS("shulker_box")) == std::string::npos || !hover.hasItems) {
        shown = false;
        return;
    }
    title = hover.label.substr(0, hover.label.find('\n'));      // first line only
    tint = color ? dye(hover.item->name) : Color{1, 1, 1, 1};
    slotTint = colorSlots ? dye(hover.item->name) : Color{1, 1, 1, 1};
    items.assign(27, std::nullopt);
    for (const auto& [slot, item] : hover.items)
        if (slot >= 0 && slot < 27) items[slot] = item;          // the DLL does not check the slot
    shown = true;
}

Color ShulkerPreview::dye(const std::string& item) {
    static const std::map<std::string, Color> colors = {
        {"undyed", {0.592157f, 0.415686f, 0.592157f, 1}}, {"white", {1, 1, 1, 1}}, {"orange", {0.952941f, 0.443137f, 0.0509804f, 1}},
        {"magenta", {0.717647f, 0.235294f, 0.678431f, 1}}, {"light_blue", {0.219608f, 0.690196f, 0.85098f, 1}}, {"yellow", {0.988235f, 0.776471f, 0.137255f, 1}},
        {"lime", {0.443137f, 0.737255f, 0.0941176f, 1}}, {"pink", {0.952941f, 0.545098f, 0.666667f, 1}}, {"gray", {0.235294f, 0.25098f, 0.266667f, 1}},
        {"light_gray", {0.537255f, 0.537255f, 0.501961f, 1}}, {"cyan", {0.0862745f, 0.52549f, 0.568627f, 1}}, {"purple", {0.439216f, 0.141176f, 0.65098f, 1}},
        {"blue", {0.192157f, 0.2f, 0.596078f, 1}}, {"brown", {0.439216f, 0.27451f, 0.152941f, 1}}, {"green", {0.32549f, 0.415686f, 0.117647f, 1}},
        {"red", {0.596078f, 0.141176f, 0.133333f, 1}}, {"black", {0.121569f, 0.121569f, 0.137255f, 1}}};
    const auto it = colors.find(item.substr(0, item.find(XS("_shulker"))));
    return it == colors.end() ? Color{1, 1, 1, 1} : it->second;
}
