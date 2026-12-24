#include "PickUp.h"
#include <algorithm>
#include <cmath>
#include <format>
#include "../core/Memory.h"
#include "../sdk/Game.h"

PickUp::PickUp() : HudModule(0, Category::Category0, XS("Notifies you when you picked up an item")) {
    font.add(XS("Noto Sans"), 0).add(XS("Mojangles"), 1);
    addEnum(XS("Font"), XS(""), &font, 0);
    addFloat(XS("Size"), XS(""), &size, 1.0f, 0.5f, 2.0f);
    addBool(XS("Background"), XS("Renders a background behind the text"), &background, true);
    addColor(XS("Background color"), XS(""), &backgroundColor, Color{0.3137255012989044f, 0.3137255012989044f, 0.3137255012989044f, 0.5647059082984924f}, [this] { return background; });
    addBool(XS("Shadow"), XS("Displays a shadow behind the text"), &shadow, true);
    addBool(XS("Rainbow text"), XS(""), &rainbowText, false, [this] { return !useRarityColor; });
    addColor(XS("Text color"), XS(""), &textColor, Color{0.7843137383460999f, 0.7843137383460999f, 0.7843137383460999f, -1.0f}, [this] { return !rainbowText && !useRarityColor; });
    addBool(XS("Simple names"), XS(""), &simpleNames, false);
    addBool(XS("Show item"), XS(""), &showItem, true);
    addBool(XS("Use rarity color"), XS("Uses the rarity color for the item text"), &useRarityColor, false);
}

// 0x298810
std::string PickUp::getName() {
    return XS("PickUp");
}

// 0x298970
std::string PickUp::getTranslationKey() {
    return XS("mod.pick_up.name");
}

// 0x298b10
void PickUp::onReceivePacket(void* packet, bool* cancel) {
    if (sdk::getPacketId(packet) != 0x1E || !sdk::backend().stackChanges) return;   // InventoryTransaction
    for (const sdk::StackChange& c : sdk::backend().stackChanges(packet)) {
        if (c.afterCount == 0) continue;
        int gained = c.afterCount;
        if (c.beforeCount != 0) {                           // existing stack: same item, larger count
            if (c.before != c.after || c.beforeCount >= c.afterCount) continue;
            gained -= c.beforeCount;
        }
        const auto known = std::find_if(entries.begin(), entries.end(), [&](const Entry& e) { return e.name == c.after; });
        if (known != entries.end()) {
            known->count += gained;
            known->time = sdk::clockMillis();
            return;                                         // the DLL stops at the first completed line
        }
        entries.push_back({c.item, sdk::clockMillis(), gained, c.after});
    }
}

// 0x298d80
void PickUp::initPosition() {
    if (x != -1.0f || y != -1.0f) return;
    x = 2.0f;
    y = 2.0f;
    anchor.selected = 3;
}

// 0x299010
void PickUp::render() {
    const std::int64_t now = sdk::clockMillis();
    std::erase_if(entries, [now](const Entry& e) { return now - e.time > 3000; });   // shown for three seconds
    if (entries.empty()) return;
    const Vec2 total = getSize();
    const int f = font.selected == 1 ? 6 : 7;
    const float height = size + size + std::max(sdk::getTextHeight(size, f), size * 12.0f);
    const bool right = anchor.selected & 1;
    const Vec2 at = getPosition(x, y);
    if (background) {
        sdk::draw::begin(sdk::draw::Triangles);
        float top = at.y;
        for (int row = 0; const Entry& e : entries) {
            float w = size + size + sdk::getTextWidth(label(e), size, f);
            const float left = at.x + (right ? total.x - w : 0.0f);
            if (showItem) w += size * 14.0f;
            top = at.y + float(row++) * height;
            sdk::draw::rect({left, top, w + left + size, top + height}, backgroundColor, backgroundColor.a);
        }
        sdk::draw::end();
    }
    float widest = 0;
    for (int row = 0; const Entry& e : entries) {
        const std::string text = label(e);
        float w = size + size + sdk::getTextWidth(text, size, f);
        const float left = (right ? total.x - w : 0.0f) + at.x, top = float(row++) * height + at.y;
        const sdk::ItemStack stack = sdk::makeStack(e.item, e.name);
        if (showItem) {
            const float k = size / 1.5f, ix = size * 4.0f + w + left, iy = height * 0.5f + top - size * 12.0f * 0.5f + size;
            if (stack.name.ends_with(XS("fence_gate"))) {
                sdk::draw::push();
                sdk::draw::isometric(ix + k * 8.0f, iy + k * 18.0f, k);
                sdk::draw::block(stack);
                sdk::draw::pop();
            } else sdk::draw::stack(stack, {ix, iy}, 1.0f, k, false);
            w += size * 14.0f;
        }
        drawEntry(text, left, top, height, unsigned(stack.rarity));
        widest = std::max(widest, w);
    }
    lastSize.x = widest;
}

// 0x29c130
void PickUp::renderInEditor(bool selected) {
    if (entryCount() == 0) {
        const std::string sample = XS("0x item");
        const int f = font.selected == 1 ? 6 : 7;
        const float h = size + size + sdk::getTextHeight(size, f), w = sdk::getTextWidth(sample, size, f) + size + size;
        lastSize.x = (showItem ? size * 14.0f : 0.0f) + w;
        const Vec2 p = getPosition(x, y);
        sdk::draw::begin(sdk::draw::Triangles);
        sdk::draw::rect({p.x, p.y, w + p.x + size, p.y + h}, backgroundColor, backgroundColor.a);
        sdk::draw::end();
        drawEntry(sample, p.x, p.y, h, 0);
    } else render();
    if (selected) drawEditorOverlay();
}

// 0x29c4b0
Vec2 PickUp::getSize() {
    const float line = size + size + sdk::getTextHeight(size, font.selected == 1 ? 6 : 7);
    return {std::max(size * 10.0f, lastSize.x), std::max(line, static_cast<float>(entryCount()) * line)};
}

std::size_t PickUp::entryCount() const {
    return entries.size();
}

void PickUp::drawEntry(const std::string& text, float left, float top, float height, unsigned rarity) {
    static constexpr Color rarities[] = {{0.7764706f, 0.7764706f, 0.7764706f, 1}, {0.02745098f, 0.6745098f, 0.02745098f, 1}, {0.6156863f, 0.2039216f, 0.6156863f, 1}, {1, 0.6666667f, 0, 1}};
    Color c = rainbowText ? rainbow() : textColor;
    if (useRarityColor && rarity < 4) c = rarities[rarity];
    const int f = font.selected == 1 ? 6 : 7;
    sdk::drawText({left + size, top + height * 0.5f - sdk::getTextHeight(size, f) * 0.5f + size}, text, c, size, f, shadow);
}

std::string PickUp::label(const Entry& e) const {
    if (!simpleNames) return std::format("{}x {}", e.count, e.name);
    return std::format("{}x {}", e.count, sdk::prettyName(e.name));
}
