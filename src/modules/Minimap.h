#pragma once
#include <cstdint>
#include <unordered_map>
#include "../sdk/Game.h"
#include "../core/HudModule.h"

// vtable 0x7ada40, constructor 0x25ff20
class Minimap final : public HudModule {
public:
    struct Tile { sdk::Mesh mesh; std::int64_t time; };   // 2 x 2 chunks, one pixel per block
    bool clearChunks{};                           // 0xB0
    bool update{};                                // 0xB1
    bool checkGenerated{};                        // 0xB2
    bool updateOnDelay{};                         // 0xB3
    int updateDelay{};                            // 0xB4
    int radius{};                                 // 0xB8
    float size{};                                 // 0xBC
    bool chunkBorders{};                          // 0xC0
    std::byte _unkC1[3]{};
    Color chunkBorderColor{};                     // 0xC4
    bool slimeChunks{};                           // 0xD4
    std::byte _unkD5[3]{};
    Color slimeChunkColor{};                      // 0xD8
    bool mapBackground{};                         // 0xE8
    bool playerIcon{};                            // 0xE9
    std::byte _unkEA[2]{};
    float iconSize{};                             // 0xEC
    std::byte _unkF0[352]{};
    sdk::Mesh background{};                       // 0x250
    std::byte _unk258[624]{};
    sdk::Mesh icon{};                             // 0x4C8
    std::byte _unk4D0[624]{};
    std::unordered_map<std::uint64_t, Tile> tiles{}; // 0x740
    std::vector<ChunkPos> updatedChunks{};        // 0x780

    Minimap();
    std::string getName() override;  // 1 0x268160
    std::string getTranslationKey() override;  // 3 0x2682b0
    void onEnable() override;  // 11 0x268450
    void onFrame() override;  // 13 0x268590
    void onReceivePacket(void* packet, bool* cancel) override;  // 23 0x269a30
    void initPosition() override;  // 39 0x269ae0
    void render() override;  // 40 0x269e00
    Vec2 getSize() override;  // 42 0x26c720
    static std::uint64_t key(int cx, int cz);     
    bool ready(int cx, int cz) const;             
    bool buildTile(int cx, int cz);               // 0x2691c0
    void prepare();                               // 0x26c390
};
#if defined(_MSC_VER)
ODERSO_OFFSET(Minimap, clearChunks, 0xB0);
ODERSO_OFFSET(Minimap, update, 0xB1);
ODERSO_OFFSET(Minimap, checkGenerated, 0xB2);
ODERSO_OFFSET(Minimap, updateOnDelay, 0xB3);
ODERSO_OFFSET(Minimap, updateDelay, 0xB4);
ODERSO_OFFSET(Minimap, radius, 0xB8);
ODERSO_OFFSET(Minimap, size, 0xBC);
ODERSO_OFFSET(Minimap, chunkBorders, 0xC0);
ODERSO_OFFSET(Minimap, chunkBorderColor, 0xC4);
ODERSO_OFFSET(Minimap, slimeChunks, 0xD4);
ODERSO_OFFSET(Minimap, slimeChunkColor, 0xD8);
ODERSO_OFFSET(Minimap, mapBackground, 0xE8);
ODERSO_OFFSET(Minimap, playerIcon, 0xE9);
ODERSO_OFFSET(Minimap, iconSize, 0xEC);
ODERSO_OFFSET(Minimap, background, 0x250);
ODERSO_OFFSET(Minimap, icon, 0x4C8);
ODERSO_OFFSET(Minimap, tiles, 0x740);
ODERSO_OFFSET(Minimap, updatedChunks, 0x780);
#endif
