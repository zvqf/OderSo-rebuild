#include <algorithm>
#include <cmath>
#include <cstring>
#include "Tessellator.h"
namespace game {
static constexpr float rad = 0.017453292f;
static void resetMesh(std::byte* mesh) {           // 0x140000
    mesh[0] = std::byte{0};
    field<std::vector<MeshData::B12>>(mesh, 0x08).clear();
    field<std::vector<std::uint32_t>>(mesh, 0x68).clear();
    field<std::vector<MeshData::B8>>(mesh, 0x98).clear();
    static const std::uint32_t bounds[] = {0x7f7fffff, 0xff7fffff, 0x7f7fffff, 0x7f7fffff, 0x7f7fffff, 0x7f7fffff, 0xff7fffff, 0xff7fffff, 0xff7fffff, 0xff7fffff};
    std::memcpy(mesh + 0x128, bounds, sizeof bounds);
    std::memset(mesh + 0x150, 0, 15);
}
void Tessellator::clear() {
    field<int>(this, 0x298) = 0; field<bool>(this, 0x255) = false; field<bool>(this, 0x2A0) = false; field<bool>(this, 0x1C8) = false;
    resetMesh(reinterpret_cast<std::byte*>(this) + 8);
    field<bool>(this, 0) = false; field<bool>(this, 0x168) = false; field<bool>(this, 0x1B4) = false; field<bool>(this, 0x194) = false;
}
void Tessellator::begin(int mode, int vertices, bool quads) {
    if (field<bool>(this, 0x2A0) || field<bool>(this, 0x255)) return;
    clear();
    field<std::uint8_t>(this, 8) = static_cast<std::uint8_t>(mode);
    field<bool>(this, 0x2A1) = quads; field<bool>(this, 0x254) = false; field<bool>(this, 0x2A0) = true; field<int>(this, 0x20C) = 0;
    field<std::uint64_t>(this, 0x1F0) = field<std::uint64_t>(this, 0x1E8);   // list emptied
    format(0);
    if (vertices > 0) field<std::vector<MeshData::B12>>(this, 0x10).reserve(vertices);
}
void Tessellator::clearFull() {
    clear(); auto& m = field<MeshData>(this, 8);
    m.normals.clear(); m.a38.clear(); m.a50.clear(); m.a80.clear(); m.uv1.clear(); m.uv2.clear(); m.aE0.clear(); m.aF8.clear(); m.a110.clear();
    for (const int flag : {0x188, 0x1BA, 0x1BE, 0x1C4, 0x1A0, 0x1AC}) field<bool>(this, flag) = false;
}
void Tessellator::beginFull(int mode) {
    if (building() || field<bool>(this, 0x255)) return;
    clearFull();
    field<std::uint8_t>(this, 8) = static_cast<std::uint8_t>(mode);
    field<bool>(this, 0x2A1) = false; field<bool>(this, 0x254) = false; field<bool>(this, 0x2A0) = true; field<int>(this, 0x20C) = 0;
    field<std::uint64_t>(this, 0x1F0) = field<std::uint64_t>(this, 0x1E8);
    format(0);
}
void Tessellator::vertex(float x, float y, float z) {
    if (field<int>(this, 0x298) == field<int>(this, 0x29C)) return;
    ++field<int>(this, 0x298); field<bool>(this, 0) = true;
    field<std::vector<MeshData::B12>>(this, 0x10).push_back({{x, y, z}});
    if (field<bool>(this, 0x1B4)) field<std::vector<std::uint32_t>>(this, 0x70).push_back(field<std::uint32_t>(this, 0x1B0));
    if (field<bool>(this, 0x194)) field<std::vector<MeshData::B8>>(this, 0xA0).push_back(field<MeshData::B8>(this, 0x18C));
}
void Tessellator::vertexUV(float x, float y, float z, float u, float v) {
    field<bool>(this, 0x194) = true; field<MeshData::B8>(this, 0x18C) = {{u, v}};
    format(4); vertex(x, y, z);
}
void Tessellator::color(float r, float g, float b, float a) {
    const auto c = [](float v) { return static_cast<std::uint32_t>(static_cast<int>(v * 255.0f)); };
    field<bool>(this, 0x1B4) = true;
    field<std::uint32_t>(this, 0x1B0) = (c(r) & 0xFF) | (c(g) & 0xFF) << 8 | (c(b) & 0xFF) << 16 | c(a) << 24;
    format(1);
}
void Tessellator::quad(float x0, float y0, float x1, float y1) {   // y1 at the bottom
    vertex(x0, y1); vertex(x1, y1); vertex(x1, y0); vertex(x1, y0); vertex(x0, y0); vertex(x0, y1);
}
void Tessellator::rect(float x0, float y0, float x1, float y1, float r, float g, float b, float a) { color(r, g, b, a); quad(x0, y0, x1, y1); }
void Tessellator::rounded(float x, float y, float w, float h, float step, Color c, float radius, int corners) {   // 0x10, 0x20, 0x40: without the middle, the top, the bottom
    const float r = std::min({radius, w * 0.5f, h * 0.5f}), x1 = x + w, y1 = y + h;
    color(c.r, c.g, c.b, c.a);
    if (!(corners & 0x10)) quad(x, y + r, x1, y1 - r);
    if (!(corners & 0x20)) quad(x + r, y, x1 - r, y + r);
    if (!(corners & 0x40)) quad(x + r, y1 - r, x1 - r, y1);
    const Vec2 corner[] = {{x1 - r, y1 - r}, {x + r, y1 - r}, {x + r, y + r}, {x1 - r, y + r}};
    static constexpr int bit[] = {1, 2, 8, 4};
    for (int k = 0; k < 4; ++k) {
        if (!(corners & bit[k])) continue;
        const float end = 90.0f * (k + 1);
        for (float a = 90.0f * k; a < end;) {
            const float n = step + a, b = std::min(n, end);
            tri({std::cos(b * rad) * r + corner[k].x, std::sin(b * rad) * r + corner[k].y}, {std::cos(a * rad) * r + corner[k].x, std::sin(a * rad) * r + corner[k].y}, corner[k]);
            a = n;
        }
    }
}
void Tessellator::outline(float x, float y, float w, float h, float step, Color f, Color o, float t, float radius, int parts) {
    if (t == 0) { rounded(x, y, w, h, step, f, radius, parts); return; }
    const float r = std::min({radius, w * 0.5f, h * 0.5f}), x1 = x + w, y1 = y + h, i = r - t;
    const auto fill = [&] { color(f.r, f.g, f.b, f.a); }; const auto border = [&] { color(o.r, o.g, o.b, o.a); };
    if (!(parts & 0x10)) { border(); quad(x, y + r, x + t, y1 - r); fill(); quad(x + t, y + r, x + r, y1 - r); }
    if (!(parts & 0x20)) { border(); quad(x1 - t, y + r, x1, y1 - r); fill(); quad(x1 - r, y + r, x1 - t, y1 - r); }
    if (!(parts & 0x40)) { border(); quad(x + r, y, x1 - r, y + t); fill(); quad(x + r, y + t, x1 - r, y + r); }
    if (!(parts & 0x80)) { border(); quad(x + r, y1 - t, x1 - r, y1); fill(); quad(x + r, y1 - r, x1 - r, y1 - t); }
    if (!(parts & 0x100)) { fill(); quad(x + r, y + r, x1 - r, y1 - r); }
    const Vec2 corner[] = {{x1 - r, y1 - r}, {x + r, y1 - r}, {x + r, y + r}, {x1 - r, y + r}};
    static constexpr int bit[] = {1, 2, 8, 4};
    for (int k = 0; k < 4; ++k) {
        if (!(parts & bit[k])) continue;
        const float end = 90.0f * (k + 1);
        for (float a = 90.0f * k; a < end;) {
            const float n = step + a, b = std::min(n, end);
            const auto at = [&](float angle, float q) { return Vec2{std::cos(angle * rad) * q + corner[k].x, std::sin(angle * rad) * q + corner[k].y}; };
            const Vec2 oa = at(a, r), ia = at(a, i), ob = at(b, r), ib = at(b, i);
            border(); tri(oa, ia, ob); tri(ia, ib, ob);
            fill(); tri(ib, ia, corner[k]);
            a = n;
        }
    }
}
void Tessellator::circle(Vec2 c, Vec2 r, Color q, float step) {
    color(q.r, q.g, q.b, q.a);
    for (float a = 0; a < 360.0f;) {
        const float n = step + a, b = std::min(n, 360.0f);
        tri({std::cos(b * rad) * r.x + c.x, std::sin(b * rad) * r.y + c.y}, {std::cos(a * rad) * r.x + c.x, std::sin(a * rad) * r.y + c.y}, c);
        a = n;
    }
}
void Tessellator::half(Vec2 a, Vec2 b, float width) {
    const float dy = a.y - b.y, dx = a.x - b.x, n = std::sqrt(dy * dy + dx * dx), px = (-dy / n) * width, py = (dx / n) * width;
    tri({a.x + px, a.y + py}, {a.x - px, a.y - py}, {b.x - px, b.y - py});
    tri({a.x + px, a.y + py}, {b.x + px, b.y + py}, {b.x - px, b.y - py});
}
void Tessellator::line(Vec2 a, Vec2 b, float width, Color c) { color(c.r, c.g, c.b, c.a); half(a, b, width); half(b, a, width); }
void Tessellator::ring(Vec2 c, Vec2 r, Color q, float step, float width) {
    for (float a = 0; a < 360.0f;) {
        const float n = step + a, b = std::min(n, 360.0f);
        const Vec2 from{std::cos(a * rad) * r.x + c.x, std::sin(a * rad) * r.y + c.y}, to{std::cos(b * rad) * r.x + c.x, std::sin(b * rad) * r.y + c.y};
        color(q.r, q.g, q.b, q.a); half(to, from, width); half(from, to, width);
        a = n;
    }
}
}
