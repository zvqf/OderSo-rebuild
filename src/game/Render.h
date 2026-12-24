#pragma once
// Real drawing: the game's interface context, materials, meshes and text.
#include <optional>
#include <string>
#include "../sdk/Game.h"
#include "Tessellator.h"
namespace game::render {
bool ready();                                      // rendering addresses found
bool locate();
void setGame(void* clientInstance, void* minecraftGame);
void beginUI(void* uiContext); void loadMaterials();                     // 0xc4950
void beginLevel(void* screenContext);              // 0xc7630
void finish();                                     // no drawing possible until the next begin
void execute(const std::string& op, const std::vector<float>& v, const std::string& text);   // sdk::Backend::draw
float textWidth(const std::string& s, float size, int font);   // 0xc0bd0
float textHeight(float size, int font);            // 0xc7800
float fontHeight(float size, int font);            // 0xc7850
void text(Vec2 at, const std::string& s, Color c, float size, float alpha, int font, bool shadow);   // 0xc83b0
void flush();                                      // 0xc7d00
void forget();                                     // kept meshes: release before leaving or changing world
std::optional<Vec2> toScreen(Vec3 at);             // 0xca030
bool hasHead(const std::string& player);            // 0xd35b0
float labelHeight(const std::string& s);           // 0x168370
bool addImage(const std::string& name, const sdk::Image& image);   // 0xcd340, name "mario/..."
void outlineBlock(const sdk::Box& box, bool through, const Color* inside, const Color* edge, float width);   // 0x4d5db0 and 0x4d57f0
bool crosshair(const std::string& file, void* texture, Vec2 at, Vec2 size, Color c, bool inverted);   // file on disk, or a texture of the game
}
