#include "Subtitles.h"
#include <algorithm>
#include <cmath>
#include <format>
#include "../core/Memory.h"
#include "../sdk/Game.h"

const Subtitles::Place* Subtitles::Sound::nearest(Vec3 to) const {
    const Place* best = nullptr;
    float d = -1.0f;
    for (const Place& q : places) {
        if (q.everywhere) return &q;                    // takes priority over distance
        const float x = q.position.x - to.x, y = q.position.y - to.y, z = q.position.z - to.z, r = std::sqrt(z * z + x * x + y * y);
        if (d == -1.0f || r < d) { d = r; best = &q; }
    }
    return best;
}
bool Subtitles::Sound::audible(Vec3 from) const {
    const Place* q = nearest(from);
    if (!q) return false;
    const float x = from.x - q->position.x, y = from.y - q->position.y, z = from.z - q->position.z;
    return std::sqrt(z * z + x * x + y * y) < 20.0f || q->everywhere;
}


Subtitles::Subtitles() : Module(0, Category::Category0, XS("Displays subtitles for sounds, like in Minecraft: Java Edition")) {
    addFloat(XS("Size"), XS(""), &size, 1.0f, 0.5f, 2.0f);
    addColor(XS("Text color"), XS(""), &textColor, Color{1.0f, 1.0f, 1.0f, -1.0f});
    addColor(XS("Background color"), XS(""), &backgroundColor, Color{0.0f, 0.0f, 0.0f, 0.800000011920929f});
    font.add(XS("Noto Sans"), 0).add(XS("Mojangles"), 1);
    addEnum(XS("Font"), XS(""), &font, 0);
}

// 0x212b90
std::string Subtitles::getName() {
    return XS("Subtitles");
}

// 0x212cf0
std::string Subtitles::getTranslationKey() {
    return XS("mod.subtitles.name");
}

// 0x212e80
void Subtitles::onRender14(void* ctx) {
    if (!sdk::getLocalPlayer()) return;
    const Vec3 me = sdk::getPlayerPosition();
    const Vec2 look = sdk::backend().playerRotation;        // tangage, lacet
    // raw angles, without the usual quarter turn: that is what the DLL computes
    const float yaw = look.y * 0.017453292f, pitch = look.x * 0.017453292f;
    const Vec3 front{std::cos(yaw) * std::cos(pitch), std::sin(pitch), std::sin(yaw) * std::cos(pitch)};
    const std::int64_t now = sdk::clockMillis();
    shown.clear();
    for (std::size_t i = 0; i < captions.size(); ++i) {     // the item after a removal waits for the next frame, as in the DLL
        Sound& sound = captions[i].sound;
        std::erase_if(sound.places, [&](const Place& q) { return now - q.time > 3000; });   // 0x35450
        if (sound.places.empty()) { captions.erase(captions.begin() + i); continue; }
        if (sound.audible(me)) shown.push_back(sound);
    }
    if (shown.empty()) return;
    const int f = font.selected == 1 ? 6 : 7;
    float widest = 0;
    for (const Sound& q : shown) widest = std::max(widest, sdk::getTextWidth(q.text, size, f));
    const float half = (widest + sdk::getTextWidth("<", size, f) + sdk::getTextWidth(" ", size, f) + sdk::getTextWidth(">", size, f) + sdk::getTextWidth(" ", size, f)) * 0.5f;
    const float height = sdk::getTextHeight(size, f);
    const sdk::GuiData gui = sdk::getGuiData();
    const float middle = size * -4.0f + (gui.width - half), left = middle - half, right = half + middle;
    sdk::draw::tint({1, 1, 1, 1});
    int row = 0;
    for (const Sound& q : shown) {
        const Place* at = q.nearest(me);
        if (!at) continue;
        const float dx = at->position.x - me.x, dy = at->position.y - me.y, dz = at->position.z - me.z, far = std::sqrt(dx * dx + dy * dy + dz * dz);
        const float w = sdk::getTextWidth(q.text, size, f), age = float(now - at->time) / 3000.0f;
        const float light = (age >= 0.0f && age <= 1.0f ? float(int(std::trunc(age * -180.0f + 255.0f)) & 255) : 75.0f) / 255.0f;   // darkens in 3 s
        const Color c{textColor.r * light, textColor.g * light, textColor.b * light, textColor.a};
        const float y = (size * -35.0f + gui.height) - float(row) * (height + 1.0f);
        if (front.z * (dz / far) + front.x * (dx / far) + front.y * (dy / far) <= 0.5f) {   // out of sight: arrow
            const float side = (dz / far) * -std::cos(yaw) + (dx / far) * std::sin(yaw);
            if (side < 0.0f) sdk::drawText({left, y - height * 0.5f}, "<", c, size, f, true);
            else if (side > 0.0f) sdk::drawText({right - sdk::getTextWidth(">", size, f), y - height * 0.5f}, ">", c, size, f, true);
        }
        sdk::drawText({w * -0.5f + middle, y - height * 0.5f}, q.text, c, size, f, true);
        ++row;
    }
    const float x0 = left - size, x1 = x0 + (half + half + size), y0 = (size * -35.0f + gui.height) - float(row) * (height + 1.0f), y1 = y0 + (height + size) * float(row + 1);
    sdk::draw::begin(sdk::draw::Triangles);
    sdk::draw::color(backgroundColor);
    for (const Vec2 v : {Vec2{x0, y0}, {x0, y1}, {x1, y0}, {x0, y1}, {x1, y1}, {x1, y0}}) sdk::draw::vertex(v.x, v.y);
    sdk::draw::end();
}

// 0x214830
void Subtitles::onReceivePacket(void* packet, bool* cancel) {
    // LevelEvent (0x19) 2001: block broken
    if (sdk::getPacketId(packet) == 0x19 && sdk::at<short>(packet, 0x30) == 2001) add(XS("Break"), sdk::at<Vec3>(packet, 0x34), false);
}

void Subtitles::add(const std::string& text, Vec3 position, bool everywhere) {
    const Place at{position, everywhere, sdk::clockMillis()};
    for (Caption& c : captions)
        if (c.text == text) {                               // 0x35170: same place replaced, otherwise added
            std::erase_if(c.sound.places, [&](const Place& q) { return q.position.x == position.x && q.position.y == position.y && q.position.z == position.z; });
            c.sound.places.push_back(at);
            return;
        }
    Caption c;
    c.text = c.sound.text = text;
    c.sound.places.push_back(at);
    captions.push_back(std::move(c));
}
