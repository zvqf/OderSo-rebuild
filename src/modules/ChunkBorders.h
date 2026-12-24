#pragma once
#include "../sdk/Game.h"
#include "../core/HudModule.h"

// vtable 0x7b7700, constructor 0x3a1af0
class ChunkBorders final : public Module {
public:
    bool showGrid{};                              // 0x80
    bool lastShowGrid{};                          // 0x81
    bool showCellBorders{};                       // 0x82
    bool lastShowCellBorders{};                   // 0x83
    Color gridColor{};                            // 0x84
    Color lastGridColor = {1, 1, 0, 1};           // 0x94
    Color cellBorderColor{};                      // 0xA4
    Color lastCellBorderColor = {1, 1, 1, 1};     // 0xB4
    Color cellSideColor{};                        // 0xC4
    Color lastCellSideColor = {1, 1, 1, 1};       // 0xD4
    Color cubeOutlineColor{};                     // 0xE4
    Color lastCubeOutlineColor = {1, 1, 1, 1};    // 0xF4
    bool dirty = true;                            // 0x104
    std::byte _unk105[3]{};
    Vec3 meshOrigin{};                            // 0x108
    ChunkPos lastChunk{};                         // 0x114
    std::byte _unk11C[4]{};
    sdk::Mesh mesh{};                             // 0x120

    ChunkBorders();
    std::string getName() override;  // 1 0x3a3fa0
    std::string getTranslationKey() override;  // 3 0x3a4100
    void onEnable() override;  // 11 0x3a4290
    void onRenderLevel(void* ctx) override;  // 15 0x3a4420
    void drawFrom(Vec3 origin);                   
};
#if defined(_MSC_VER)
ODERSO_OFFSET(ChunkBorders, showGrid, 0x80);
ODERSO_OFFSET(ChunkBorders, lastShowGrid, 0x81);
ODERSO_OFFSET(ChunkBorders, showCellBorders, 0x82);
ODERSO_OFFSET(ChunkBorders, lastShowCellBorders, 0x83);
ODERSO_OFFSET(ChunkBorders, gridColor, 0x84);
ODERSO_OFFSET(ChunkBorders, lastGridColor, 0x94);
ODERSO_OFFSET(ChunkBorders, cellBorderColor, 0xA4);
ODERSO_OFFSET(ChunkBorders, lastCellBorderColor, 0xB4);
ODERSO_OFFSET(ChunkBorders, cellSideColor, 0xC4);
ODERSO_OFFSET(ChunkBorders, lastCellSideColor, 0xD4);
ODERSO_OFFSET(ChunkBorders, cubeOutlineColor, 0xE4);
ODERSO_OFFSET(ChunkBorders, lastCubeOutlineColor, 0xF4);
ODERSO_OFFSET(ChunkBorders, dirty, 0x104);
ODERSO_OFFSET(ChunkBorders, meshOrigin, 0x108);
ODERSO_OFFSET(ChunkBorders, lastChunk, 0x114);
ODERSO_OFFSET(ChunkBorders, mesh, 0x120);
#endif
