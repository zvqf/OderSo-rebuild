#pragma once
#include <vector>
#include "../sdk/Game.h"
#include "../core/HudModule.h"

// vtable 0x7b1c40, constructor 0x2b2070
class DebugUtils final : public Module {
public:
    struct Label { Vec3 at; std::string text; Color color; float scale = 1.0f; bool centered = true, facing = true, flat = false; };   // 0x48 bytes
    struct Blocks { std::vector<const void*> blocks; BlockPos size; int floor = 0; };   // cube of blocks read at once (0x197060)
    struct Renderer {                                   // one display; same virtual entries as the DLL, entry 0 registers the settings
        virtual void registerSettings() {}
        virtual bool available() { return true; }       // 1
        virtual void refresh() {}                       // 2: every refreshRate ticks
        virtual void tick() {}                          // 3
        virtual void build(const Blocks& blocks, BlockPos from) {}   // 4
        virtual void frame() {}                         // 5
        virtual bool hasFaces() { return true; }        // 6
        virtual bool hasLabels() { return false; }      // 7
        virtual bool hasLines() { return false; }       // 8
        bool active() { return enabled && available(); }// 0x3fae90
        std::byte _unk8[64]{};
        bool enabled{};                                 // 0x48
        std::byte _unk49[31]{};
        std::vector<Label> labels;                      // 0x68
        std::vector<Vec3> vertices;                     // 0x80
        Vec3 origin;                                    // 0x98: camera at computation time
        bool byDefault = false, hidden = false;         // 0xA4
        sdk::Mesh* faces = nullptr;                          // 0xA8
        sdk::Mesh* lines = nullptr;                          // 0xB0
    };
    struct BlockStandingOn final : Renderer {
        float radius{};                             // 0xB8
        Color playerColor{};                        // 0xBC
        Color entityColor{};                        // 0xCC
        std::byte _unkDC[4]{};
    };
    struct Collisions final : Renderer {
        Color outlineColor{};                       // 0xB8
        int radius{};                               // 0xC8
        std::byte _unkCC[4]{};
    };
    struct HeightMap final : Renderer {
        Color blockColor{};                         // 0xB8
        Color rainColor{};                          // 0xC8
        std::byte _unkD8[8]{};
    };
    struct MobPath final : Renderer {
        Color boxColor{};                           // 0xB8
        Color currentColor{};                       // 0xC8
        bool showGoal{};                            // 0xD8
        std::byte _unkD9[3]{};
        Color goalColor{};                          // 0xDC
        bool showBoxType{};                         // 0xEC
        std::byte _unkED[3]{};
        Color textColor{};                          // 0xF0
        bool showPath{};                            // 0x100
        std::byte _unk101[7]{};
    };
    struct NeighborsUpdate final : Renderer {
        Color boxColor{};                           // 0xB8
        bool showUpdateCount{};                     // 0xC8
        std::byte _unkC9[3]{};
        Color textColor{};                          // 0xCC
        std::byte _unkDC[28]{};
    };
    struct Note final : Renderer {
        bool showServerWarning{};                   // 0xB8
        bool useNoteColor{};                        // 0xB9
        std::byte _unkBA[2]{};
        Color textColor{};                          // 0xBC
        std::byte _unkCC[4]{};
        EnumSetting displayedText{};                // 0xD0
        EnumSetting displayedNote{};                // 0xF0
        EnumSetting displayedAccidental{};          // 0x110
    };
    struct PowerLevel final : Renderer {
        bool showPowerLevel{};                      // 0xB8
        bool showRepeaterDelay{};                   // 0xB9
        std::byte _unkBA[2]{};
        Color textColor{};                          // 0xBC
        std::byte _unkCC[4]{};
    };
    struct Structures final : Renderer {
        Color boxColor{};                           // 0xB8
        Color startColor{};                         // 0xC8
        Color pieceColor{};                         // 0xD8
        std::byte _unkE8[8]{};
    };
    struct WaterLevel final : Renderer {
        Color boxColor{};                           // 0xB8
        bool showLevelText{};                       // 0xC8
        std::byte _unkC9[3]{};
        Color levelTextColor{};                     // 0xCC
        std::byte _unkDC[4]{};
    };
    int blockRadius{};                            // 0x80
    int lastRadius = 10;                          // 0x84
    int refreshRate{};                            // 0x88
    int ticks = 10;                               // 0x8C
    bool dirty = true;                            // 0x90
    bool rebuild = true;                          // 0x91
    std::byte _unk92[2]{};
    BlockPos lastBlock = {0, -500, 0};            // 0x94
    std::vector<Renderer*> renderers{};           // 0xA0

    DebugUtils();
    std::string getName() override;  // 1 0x2b3c80
    std::string getTranslationKey() override;  // 3 0x2b3df0
    void onTick() override;  // 8 0x2b3fc0
    void onEnable() override;  // 11 0x2b3f80
    void onFrame() override;  // 13 0x2b52e0
    void onRenderLevel(void* ctx) override;  // 15 0x2b4810
    void onReceivePacket(void* packet, bool* cancel) override;  // 23 0x2b5150
    void vf36() override;  // 36 0x18fcd0
    static void drawLabel(const Label& label, Vec3 camera);// 0x2b4c90; camera: position relative to the origin of the computations
    bool neighborsReady(BlockPos at) const;       // the nine chunks around the player, at their height
};
#if defined(_MSC_VER)
ODERSO_OFFSET(DebugUtils, blockRadius, 0x80);
ODERSO_OFFSET(DebugUtils, lastRadius, 0x84);
ODERSO_OFFSET(DebugUtils, refreshRate, 0x88);
ODERSO_OFFSET(DebugUtils, ticks, 0x8C);
ODERSO_OFFSET(DebugUtils, dirty, 0x90);
ODERSO_OFFSET(DebugUtils, rebuild, 0x91);
ODERSO_OFFSET(DebugUtils, lastBlock, 0x94);
ODERSO_OFFSET(DebugUtils, renderers, 0xA0);
ODERSO_OFFSET(DebugUtils::BlockStandingOn, enabled, 0x48);
ODERSO_OFFSET(DebugUtils::BlockStandingOn, radius, 0xB8);
ODERSO_OFFSET(DebugUtils::BlockStandingOn, playerColor, 0xBC);
ODERSO_OFFSET(DebugUtils::BlockStandingOn, entityColor, 0xCC);
static_assert(sizeof(DebugUtils::BlockStandingOn) == 224);
ODERSO_OFFSET(DebugUtils::Collisions, enabled, 0x48);
ODERSO_OFFSET(DebugUtils::Collisions, outlineColor, 0xB8);
ODERSO_OFFSET(DebugUtils::Collisions, radius, 0xC8);
static_assert(sizeof(DebugUtils::Collisions) == 208);
ODERSO_OFFSET(DebugUtils::HeightMap, enabled, 0x48);
ODERSO_OFFSET(DebugUtils::HeightMap, blockColor, 0xB8);
ODERSO_OFFSET(DebugUtils::HeightMap, rainColor, 0xC8);
static_assert(sizeof(DebugUtils::HeightMap) == 224);
ODERSO_OFFSET(DebugUtils::MobPath, enabled, 0x48);
ODERSO_OFFSET(DebugUtils::MobPath, boxColor, 0xB8);
ODERSO_OFFSET(DebugUtils::MobPath, currentColor, 0xC8);
ODERSO_OFFSET(DebugUtils::MobPath, showGoal, 0xD8);
ODERSO_OFFSET(DebugUtils::MobPath, goalColor, 0xDC);
ODERSO_OFFSET(DebugUtils::MobPath, showBoxType, 0xEC);
ODERSO_OFFSET(DebugUtils::MobPath, textColor, 0xF0);
ODERSO_OFFSET(DebugUtils::MobPath, showPath, 0x100);
static_assert(sizeof(DebugUtils::MobPath) == 264);
ODERSO_OFFSET(DebugUtils::NeighborsUpdate, enabled, 0x48);
ODERSO_OFFSET(DebugUtils::NeighborsUpdate, boxColor, 0xB8);
ODERSO_OFFSET(DebugUtils::NeighborsUpdate, showUpdateCount, 0xC8);
ODERSO_OFFSET(DebugUtils::NeighborsUpdate, textColor, 0xCC);
static_assert(sizeof(DebugUtils::NeighborsUpdate) == 248);
ODERSO_OFFSET(DebugUtils::Note, enabled, 0x48);
ODERSO_OFFSET(DebugUtils::Note, showServerWarning, 0xB8);
ODERSO_OFFSET(DebugUtils::Note, useNoteColor, 0xB9);
ODERSO_OFFSET(DebugUtils::Note, textColor, 0xBC);
ODERSO_OFFSET(DebugUtils::Note, displayedText, 0xD0);
ODERSO_OFFSET(DebugUtils::Note, displayedNote, 0xF0);
ODERSO_OFFSET(DebugUtils::Note, displayedAccidental, 0x110);
static_assert(sizeof(DebugUtils::Note) == 304);
ODERSO_OFFSET(DebugUtils::PowerLevel, enabled, 0x48);
ODERSO_OFFSET(DebugUtils::PowerLevel, showPowerLevel, 0xB8);
ODERSO_OFFSET(DebugUtils::PowerLevel, showRepeaterDelay, 0xB9);
ODERSO_OFFSET(DebugUtils::PowerLevel, textColor, 0xBC);
static_assert(sizeof(DebugUtils::PowerLevel) == 208);
ODERSO_OFFSET(DebugUtils::Structures, enabled, 0x48);
ODERSO_OFFSET(DebugUtils::Structures, boxColor, 0xB8);
ODERSO_OFFSET(DebugUtils::Structures, startColor, 0xC8);
ODERSO_OFFSET(DebugUtils::Structures, pieceColor, 0xD8);
static_assert(sizeof(DebugUtils::Structures) == 240);
ODERSO_OFFSET(DebugUtils::WaterLevel, enabled, 0x48);
ODERSO_OFFSET(DebugUtils::WaterLevel, boxColor, 0xB8);
ODERSO_OFFSET(DebugUtils::WaterLevel, showLevelText, 0xC8);
ODERSO_OFFSET(DebugUtils::WaterLevel, levelTextColor, 0xCC);
static_assert(sizeof(DebugUtils::WaterLevel) == 224);
#endif
