#include "HungerInfo.h"
#include <algorithm>
#include <cmath>
#include <format>
#include "../core/Memory.h"
#include "../sdk/Game.h"
#include <algorithm>
#include <cmath>
#include <utility>

HungerInfo::HungerInfo() : Module(0, Category::Category0, XS("Shows saturation, exhaustion and the food restored by the held item on the hunger bar")) {
    addBool(XS("Saturation"), XS("Shows your saturation as an outline on the hunger bar"), &saturation, true);
    addColor(XS("Saturation color"), XS("Color of the saturation outline"), &saturationColor, Color{1.0f, 0.8500000238418579f, 0.15000000596046448f, -1.0f}, [this] { return saturation || foodPreview; });
    addBool(XS("Food preview"), XS("Flashes what the held food or the cake you are looking at would restore, and milk clearing the hunger effect"), &foodPreview, true);
    addBool(XS("Exhaustion"), XS("Shows your exhaustion on the hunger bar"), &exhaustion, false);
}

// 0x3647f0
std::string HungerInfo::getName() {
    return XS("HungerInfo");
}

// 0x364960
std::string HungerInfo::getTranslationKey() {
    return XS("mod.hunger_info.name");
}

// 0x3651c0
void HungerInfo::onRender14(void* ctx) {
    sdk::HungerBar& bar = sdk::backend().hungerBar;
    if (!std::exchange(bar.drawn, false)) return;              // the bar has just been drawn by the game
    const auto& values = sdk::backend().attributes;
    if (!sdk::getLocalPlayer()) return;
    const auto food = values.find(XS("minecraft:player.hunger")), reserve = values.find(XS("minecraft:player.saturation"));
    if (food == values.end() || reserve == values.end()) return;
    const float hunger = food->second, saturated = reserve->second;
    float hungerAfter = hunger, saturatedAfter = saturated;
    const sdk::Backend& game = sdk::backend();
    if (foodPreview) {
        float gain = 0, extra = 0;
        if (game.mainHandFood && game.mainHandFood->nutrition >= 1) {
            if (hunger < 20.0f || game.mainHandFood->alwaysEdible) {
                gain = static_cast<float>(game.mainHandFood->nutrition);
                extra = game.mainHandFood->saturation * gain;
            }
        } else if (hunger < 20.0f && game.hasLevel && game.hit.type == 0
                   && (game.target.name == XS("minecraft:cake") || game.target.name.ends_with(XS("candle_cake")))) {
            gain = 2.0f;
            extra = 0.2f;
        }
        if (gain > 0) {
            hungerAfter = std::min(gain + hunger, 20.0f);
            saturatedAfter = std::min(extra + extra + saturated, hungerAfter);
        }
    }
    updateOutline();
    const float phase = static_cast<float>(sdk::clockMillis() % 1200) / 1200.0f;
    const float pulse = (1.0f - std::fabs(phase + phase + -1.0f)) * 0.65f + 0.15f;
    if (exhaustion) drawExhaustion();
    if (hunger < hungerAfter) {
        drawGain(bar.icons[bar.poisoned][1], hunger, hungerAfter, 2, pulse);
        drawGain(bar.icons[bar.poisoned][2], hunger, hungerAfter, 1, pulse);
    }
    if (foodPreview && bar.poisoned && game.mainHand && game.mainHand->name == XS("milk_bucket")) drawCured(hunger, pulse);
    drawSaturation(saturated, saturatedAfter, pulse);
}

float HungerInfo::covered(float points) {
    // an icon is worth two points; filled by quarters
    if (points <= 0) return 0;
    if (points >= 1) return 1;
    return points > 0.5f ? 0.75f : points > 0.25f ? 0.5f : 0.25f;
}

void HungerInfo::updateOutline() {
    const sdk::HungerBar& bar = sdk::backend().hungerBar;
    outlineWidth = outlineHeight = 9;
    outline.assign(81, 0);
    static constexpr const char* standard = "..##......#..#....#....#...#.....#...#....#....#...#.....###.##......#.#......##.";
    for (int i = 0; i < 81; ++i) outline[i] = standard[i] == '#';
    const int w = bar.width, h = bar.height;
    if (w <= 0 || h <= 0 || bar.alpha.size() < static_cast<std::size_t>(w) * h) return;
    const auto solid = [&](int x, int y) { return x >= 0 && y >= 0 && x < w && y < h && bar.alpha[y * w + x] != 0; };
    std::vector<std::uint8_t> edge(static_cast<std::size_t>(w) * h);
    bool any = false;
    for (int y = 0; y < h; ++y)
        for (int x = 0; x < w; ++x)
            if (solid(x, y) && !(solid(x - 1, y) && solid(x + 1, y) && solid(x, y - 1) && solid(x, y + 1))) edge[y * w + x] = any = true;
    if (!any) return;
    outlineWidth = w;
    outlineHeight = h;
    outline = std::move(edge);
}

void HungerInfo::drawOutline(Vec2 at, float amount) const {
    const int first = static_cast<int>(std::round((1.0f - amount) * outlineWidth));
    const float w = 9.0f / outlineWidth, h = 9.0f / outlineHeight;
    for (int y = 0; y < outlineHeight; ++y)
        for (int x = first; x < outlineWidth; ++x) {
            if (!outline[y * outlineWidth + x]) continue;
            const float x0 = x * w + at.x, y0 = at.y + y * h, x1 = w + x0, y1 = h + y0;
            sdk::draw::vertex(x0, y1); sdk::draw::vertex(x1, y1); sdk::draw::vertex(x1, y0);
            sdk::draw::vertex(x1, y0); sdk::draw::vertex(x0, y0); sdk::draw::vertex(x0, y1);
        }
}

void HungerInfo::drawIcons(const sdk::HungerBar::Icon& icon, const std::array<bool, 10>& shown, float alpha) {
    if (icon.texture.empty()) return;
    const float w = icon.atlas.x > 0 && icon.atlas.y > 0 ? icon.atlas.x : 9.0f, h = icon.atlas.x > 0 && icon.atlas.y > 0 ? icon.atlas.y : 9.0f;
    const float u0 = icon.corner.x / w, v0 = icon.corner.y / h, u1 = (icon.corner.x + 9.0f) / w, v1 = (icon.corner.y + 9.0f) / h;
    sdk::draw::begin(sdk::draw::Triangles);
    sdk::draw::colorRGBA(1, 1, 1, alpha);
    bool any = false;
    for (int i = 0; i < 10; ++i) {
        if (!shown[i]) continue;
        const Vec2 p = sdk::backend().hungerBar.places[i];
        sdk::draw::vertexUV(p.x, p.y, 0, u0, v0); sdk::draw::vertexUV(p.x, p.y + 9.0f, 0, u0, v1); sdk::draw::vertexUV(p.x + 9.0f, p.y, 0, u1, v0);
        sdk::draw::vertexUV(p.x, p.y + 9.0f, 0, u0, v1); sdk::draw::vertexUV(p.x + 9.0f, p.y + 9.0f, 0, u1, v1); sdk::draw::vertexUV(p.x + 9.0f, p.y, 0, u1, v0);
        any = true;
    }
    if (any) sdk::draw::endTextured(icon.texture);
}

void HungerInfo::drawGain(const sdk::HungerBar::Icon& icon, float before, float after, int part, float alpha) {
    // icons that would become full (part = 2) or half full (1) by eating
    std::array<bool, 10> shown{};
    for (int i = 0; i < 10; ++i)
        shown[i] = std::clamp(static_cast<int>(after) - 2 * i, 0, 2) == part && std::max(static_cast<int>(before) - 2 * i, 0) < part;
    drawIcons(icon, shown, alpha);
}

void HungerInfo::drawCured(float hunger, float alpha) {
    // milk removes the Hunger effect: the normal bar is shown on top
    std::array<bool, 10> all{}, full{}, half{};
    all.fill(true);
    for (int i = 0; i < 10; ++i) {
        full[i] = static_cast<int>(hunger) > 2 * i + 1;
        half[i] = static_cast<int>(hunger) == 2 * i + 1;
    }
    const auto& icons = sdk::backend().hungerBar.icons[0];
    drawIcons(icons[0], all, alpha);
    drawIcons(icons[1], full, alpha);
    drawIcons(icons[2], half, alpha);
}

void HungerInfo::drawExhaustion() {
    const auto& values = sdk::backend().attributes;
    const auto it = values.find(XS("minecraft:player.exhaustion"));
    if (it == values.end()) return;
    const float part = std::min(std::max(it->second * 0.25f, 0.0f), 1.0f);
    if (part <= 0) return;
    const Vec2 at = sdk::backend().hungerBar.at;
    const float x1 = at.x + 9.0f - 8.0f + 0.0f, x0 = part * -81.0f + x1, y1 = at.y + 9.0f;
    sdk::draw::begin(sdk::draw::Triangles);
    sdk::draw::colorRGBA(1, 1, 1, 0.25f);
    sdk::draw::vertex(x0, y1); sdk::draw::vertex(x1, y1); sdk::draw::vertex(x1, at.y);
    sdk::draw::vertex(x1, at.y); sdk::draw::vertex(x0, at.y); sdk::draw::vertex(x0, y1);
    sdk::draw::end();
}

void HungerInfo::drawSaturation(float before, float after, float alpha) const {
    if (!(before < after) && !saturation) return;
    const Vec2* places = sdk::backend().hungerBar.places;
    bool any = false;
    sdk::draw::begin(sdk::draw::Triangles);
    if (saturation) {
        sdk::draw::colorRGBA(saturationColor.r, saturationColor.g, saturationColor.b, 1);
        for (int i = 0; i < 10; ++i) {
            const float amount = covered((before + -2.0f * i) * 0.5f);
            if (amount > 0) { drawOutline(places[i], amount); any = true; }
        }
    }
    if (before < after) {
        sdk::draw::colorRGBA(saturationColor.r, saturationColor.g, saturationColor.b, alpha);
        for (int i = 0; i < 10; ++i) {
            const float amount = covered((after - 2.0f * i) * 0.5f);
            if (covered((before - 2.0f * i) * 0.5f) < amount) { drawOutline(places[i], amount); any = true; }
        }
    }
    if (any) sdk::draw::end();
}
