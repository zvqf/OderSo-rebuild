#include "ArmorHUD.h"
#include <algorithm>
#include <cmath>
#include <format>
#include "../core/Memory.h"
#include "../sdk/Game.h"

ArmorHUD::ArmorHUD() : HudModule(0, Category::Category0, XS("Displays your armor")) {
    font.add(XS("Noto Sans"), 0).add(XS("Mojangles"), 1);
    addEnum(XS("Font"), XS(""), &font, 0);
    addFloat(XS("Size"), XS(""), &size, 1.0f, 0.5f, 2.0f);
    addBool(XS("Slot background"), XS("Displays hotbar slots behind the armor"), &slotBackground, false);
    addFloat(XS("Padding"), XS(""), &padding, 0.0f, 0.0f, 5.0f, [this] { return !slotBackground; });
    addBool(XS("Ignore empty slots"), XS("Ignores empty slots when rendering the ArmorHUD"), &ignoreEmptySlots, false);
    orientation.add(XS("Horizontal"), 0).add(XS("Vertical"), 1);
    addEnum(XS("Orientation"), XS(""), &orientation, 0);
    addBool(XS("Armor"), XS("Displays armor"), &armor, true);
    addBool(XS("Main hand"), XS("Displays the main hand"), &mainHand, true);
    addBool(XS("Offhand"), XS("Displays the offhand"), &offhand, true);
    durabilityDisplay.add(XS("None"), 0).add(XS("Percentage"), 1).add(XS("Durability"), 2);
    addEnum(XS("Durability Display"), XS("Displays the durability of your armor and held item"), &durabilityDisplay, 0);
    addBool(XS("Damage bar"), XS(""), &damageBar, true);
}

// 0x4b3b20
std::string ArmorHUD::getName() {
    return XS("ArmorHUD");
}

// 0x4b3c70
std::string ArmorHUD::getTranslationKey() {
    return XS("mod.armor_hud.name");
}

// 0x4b3e00
void ArmorHUD::initPosition() {
    if (x != -1.0f || y != -1.0f) return;
    x = 315.0f;
    y = 62.5f;
    anchor.selected = 3;
}

// 0x4b7b70
void ArmorHUD::render() {
    if (!sdk::getLocalPlayer()) return;
    renderSlots(false);
}

// 0x4b8330
void ArmorHUD::renderInEditor(bool selected) {
    if (!sdk::getLocalPlayer()) return;
    renderSlots(true);
    if (selected) drawEditorOverlay();
}

// 0x4b9880
Vec2 ArmorHUD::getSize() {
    const float slot = slotBackground ? 22.0f : 18.0f;
    const float text = durabilityDisplay.selected < 1 ? 0.0f : sdk::getTextHeight(0.6f, font.selected == 1 ? 6 : 7) - 3.0f;
    if (orientation.selected == 0) return {std::max(slot * size, lastSize.x), (text + text + slot) * size};
    return {slot * size, text * size + std::max(slot * size, lastSize.y)};
}

void ArmorHUD::renderSlot(const sdk::ItemStack* item, float x, float y, const char* placeholder) {
    const float slot = slotBackground ? 22.0f : 18.0f;
    const bool gate = !placeholder && item && item->name.ends_with(XS("fence_gate"));
    if (slotBackground) {
        sdk::draw::push();
        sdk::draw::translate(x, y, -30.0f);
        sdk::draw::scale(size);
        const auto strip = [](float x0, float x1, const std::string& texture) {
            sdk::draw::begin(sdk::draw::Quads);
            sdk::draw::vertexUV(x0, 0, 0, 0, 0);
            sdk::draw::vertexUV(x0, 22, 0, 0, 1);
            sdk::draw::vertexUV(x1, 22, 0, 1, 1);
            sdk::draw::vertexUV(x1, 0, 0, 1, 0);
            sdk::draw::endTextured(texture);
        };
        strip(0, 1, XS("textures/ui/hotbar_start_cap"));
        strip(21, 22, XS("textures/ui/hotbar_end_cap"));
        strip(1, 21, XS("textures/ui/hotbar_0"));
        sdk::draw::pop();
    }
    sdk::draw::push();
    if (gate) {
        sdk::draw::isometric(x + size * 8.0f, y + slot * size, size);   // only item drawn in 3D
    } else {
        const float shift = slot * 0.5f * size - size * 8.0f;
        sdk::draw::translate(x + shift, y + shift, 0.0f);
        sdk::draw::scale(size);
    }
    if (placeholder) {
        // empty slot: the game's shield and armor icon, or the "sword" cell of the sheet
        const std::string name = placeholder;
        const bool sheet = name == XS("armors_and_tools_slot_overlay");
        const float u0 = sheet ? 0.083f : 0.0f, u1 = sheet ? 0.166f : 1.0f;
        sdk::draw::begin(sdk::draw::Quads);
        sdk::draw::color(sheet ? Color{0.27f, 0.37f, 0.38f, 1.0f} : Color{1, 1, 1, 1});
        sdk::draw::vertexUV(0, 0, 0, u0, 0);
        sdk::draw::vertexUV(0, 16, 0, u0, 1);
        sdk::draw::vertexUV(16, 16, 0, u1, 1);
        sdk::draw::vertexUV(16, 0, 0, u1, 0);
        sdk::draw::endTextured(XS("textures/ui/") + name);
        sdk::draw::pop();
        return;
    }
    const int max = item->maxDamage, left = max - item->damage;
    const int percent = max > 0 ? int(float(left) / float(max) * 100.0f) : 0;
    if (gate) sdk::draw::block(*item);
    else {
        sdk::draw::stack(*item, {0, 0}, 1.0f, 1.0f, false);
        if (item->enchanted) sdk::draw::stack(*item, {0, 0}, 1.0f, 1.0f, true);
    }
    if (max > 0) {
        if (damageBar && item->damage > 0) {
            sdk::draw::begin(sdk::draw::Quads);
            const auto bar = [](float right, float bottom) {
                sdk::draw::vertex(1, 14);
                sdk::draw::vertex(1, bottom);
                sdk::draw::vertex(right, bottom);
                sdk::draw::vertex(right, 14);
            };
            sdk::draw::colorRGBA(0, 0, 0, 1);
            bar(15, 16);
            // from green (full) to red (empty)
            const float hue = std::min(float(left) / float(max), 1.0f) / 3.0f * 6.0f;
            sdk::draw::colorRGBA(hue < 1.0f ? 1.0f : 2.0f - hue, hue < 1.0f ? hue : 1.0f, 0, 1);
            bar(1.0f + float(percent) / 100.0f * 14.0f, 15);
            sdk::draw::end();
        }
        if (durabilityDisplay.selected != 0) {
            Color c{0, 1, 0, 1};
            if (percent <= 70) c = {1, 1, 0, 1};
            if (percent <= 40) c = {1, 0, 0, 1};
            if (percent <= 10) c = {0.7529412f, 0, 0.1254902f, 1};
            std::string s;
            if (durabilityDisplay.selected == 1) s = std::format("{}%", percent);
            else {
                const std::string now = std::to_string(left), full = std::to_string(max);
                // when horizontal, a long text uses two lines
                s = now + (orientation.selected == 0 && now.size() + full.size() >= 5 ? "/\n" : "/") + full;
            }
            const int f = font.selected == 1 ? 6 : 7;
            sdk::drawText({sdk::getTextWidth(s, 0.6f, f) * -0.5f + 8.0f, 16.0f}, s, c, 0.6f, f, true);
        }
    }
    sdk::draw::flush();
    sdk::draw::pop();
}

void ArmorHUD::renderSlots(bool editor) {
    const Vec2 at = getPosition(x, y);
    const float step = (slotBackground ? 22.0f : padding + 18.0f) * size;
    float px = at.x, py = at.y;
    const auto one = [&](const std::optional<sdk::ItemStack>& item, const std::string& empty) {
        if (item) renderSlot(&*item, px, py, nullptr);
        else if (editor) renderSlot(nullptr, px, py, empty.c_str());
        else if (ignoreEmptySlots) return;
        (orientation.selected == 0 ? px : py) += step;
    };
    const sdk::Backend& game = sdk::backend();
    if (armor) {
        const std::string empty[4] = {XS("empty_armor_slot_helmet"), XS("empty_armor_slot_chestplate"), XS("empty_armor_slot_leggings"), XS("empty_armor_slot_boots")};
        for (int i = 0; i < 4; ++i) one(game.armor[i], empty[i]);
    }
    if (mainHand) one(game.mainHand, XS("armors_and_tools_slot_overlay"));
    if (offhand) one(game.offhand, XS("empty_armor_slot_shield"));
    if (orientation.selected == 0) lastSize.x = px - at.x;
    else lastSize.y = py - at.y;
}
