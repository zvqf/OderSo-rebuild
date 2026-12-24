#pragma once
// Access to the game's tessellator (global 0x9756d0), same memory layout as the DLL for version 1.26.5x.
#include <cstdint>
#include <vector>
#include "../core/Types.h"
namespace game {
template <class T> T& field(void* p, std::size_t off) { return *reinterpret_cast<T*>(static_cast<std::byte*>(p) + off); }
class Tessellator {                                // view on the game's object, never constructed
public:
    void begin(int mode, int vertices = 0, bool quads = false);   // 0x151210
    void clear();                                  // 0x151370
    void beginFull(int mode);                      // 0x1513c0: for what the game fills in itself (normals, light)
    void clearFull();                              // 0x141440
    void vertex(float x, float y, float z = 0);    // 0x1516a0
    void vertexUV(float x, float y, float z, float u, float v);   // 0x151800
    void color(float r, float g, float b, float a);   // 0x151bd0, 0x151c50, 0x151ce0
    bool building() { return field<bool>(this, 0x2A0); }

    void rect(float x0, float y0, float x1, float y1, float r, float g, float b, float a);   // 0xcad40
    void rounded(float x, float y, float w, float h, float step, Color c, float radius, int corners = 15);     // 0xcb1e0; one bit per corner: bottom right, bottom left, top right, top left
    void outline(float x, float y, float w, float h, float step, Color fill, Color border, float thickness, float radius, int parts = 15);   // 0xcba80; parts: 1, 2, 4, 8 = corners drawn; 0x10 to 0x100 = left, right, top, bottom, center to omit
    void circle(Vec2 center, Vec2 radius, Color c, float step);   // 0xcaaf0
    void ring(Vec2 center, Vec2 radius, Color c, float step, float width);   // 0xca910
    void line(Vec2 a, Vec2 b, float width, Color c);   // 0xc8360
private:
    void half(Vec2 a, Vec2 b, float width);        // 0xc8230
    void quad(float x0, float y0, float x1, float y1);
    void tri(Vec2 a, Vec2 b, Vec2 c) { vertex(a.x, a.y); vertex(b.x, b.y); vertex(c.x, c.y); }
    void format(int slot) { if (!field<bool>(this, 0)) field<std::uint8_t>(this, 0x158 + slot) = 1; }   // 0x141590
};
// Mesh data (tessellator + 8, mesh + 0x58): the field by field copy of 0x151f00.
struct MeshData {
    struct B2 { std::uint8_t b[2]; }; struct B4 { std::uint8_t b[4]; }; struct B8 { float f[2]; }; struct B12 { float f[3]; }; struct B16 { float f[4]; };
    std::uint16_t mode = 0; std::byte pad[6]{};
    std::vector<B12> positions;                    // 0x08
    std::vector<B16> normals;                      // 0x20
    std::vector<B4> a38, a50;                      // 0x38, 0x50
    std::vector<std::uint32_t> colors;             // 0x68
    std::vector<B2> a80;                           // 0x80
    std::vector<B8> uv, uv1, uv2;                  // 0x98, 0xB0, 0xC8
    std::vector<B2> aE0;                           // 0xE0
    std::vector<B4> aF8;                           // 0xF8
    std::vector<std::uint8_t> a110;                // 0x110
    std::uint8_t tail[0x38]{};                     // 0x128 to 0x160: bounds then formats
};
static_assert(sizeof(MeshData) == 0x160);
}
