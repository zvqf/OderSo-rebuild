#include "BetterTooltips.h"
#include <algorithm>
#include <cmath>
#include <format>
#include "../core/Memory.h"
#include "../sdk/Game.h"

BetterTooltips::BetterTooltips() : Module(0, Category::Category0, XS("Shows more information for items when hovering them")) {
    hotbarTooltips.add(XS("Full"), 0).add(XS("Name only"), 1).add(XS("Disabled"), 2);
    addEnum(XS("Hotbar tooltips"), XS("How hotbar item tooltips are displayed"), &hotbarTooltips, 0);
    addBool(XS("Map scale"), XS("Shows the map scale of filled maps"), &mapScale, true);
    addBool(XS("Map preview"), XS("Shows a preview of filled maps"), &mapPreview, true);
    addBool(XS("Damage"), XS("Shows item damage"), &damage, true);
    addBool(XS("Hunger bars"), XS("Shows how much hunger and saturation is restored"), &hungerBars, true);
    addBool(XS("Food effects"), XS("Shows the effects food gives or removes"), &foodEffects, true);
    addBool(XS("Beehive info"), XS("Shows the bees and honey level of beehives and bee nests"), &beehiveInfo, true);
    addBool(XS("Rarity"), XS("Shows the rarity of items"), &rarity, true);
    addBool(XS("Item name"), XS("Shows the item name"), &itemName, true);
    addBool(XS("Item ID"), XS("Shows the item's ID"), &itemID, true);
    addBool(XS("Item tag count"), XS("Shows the amount of tags the item has"), &itemTagCount, true);
    addBool(XS("Disable enchantments"), XS("Disables enchantments"), &disableEnchantments, false);
    addBool(XS("Replace enchantments"), XS("Replaces enchantments with enchanted books"), &replaceEnchantments, false, [this] { return !disableEnchantments; });
}

// 0x4c8db0
std::string BetterTooltips::getName() {
    return XS("BetterTooltips");
}

// 0x4c8f20
std::string BetterTooltips::getTranslationKey() {
    return XS("mod.better_tooltips.name");
}

// 0x4cf3c0
void BetterTooltips::onTooltip(void* a, void* b) {
    mapId = 0;
    const sdk::HoveredItem& hover = sdk::backend().hovered;
    if (mapPreview && hover.item && hover.item->name == XS("filled_map")) mapId = hover.mapId;
}
