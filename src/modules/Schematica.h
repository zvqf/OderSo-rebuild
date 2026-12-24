#pragma once
#include <optional>
#include <string>
#include <vector>
#include "../sdk/Game.h"
#include <future>
#include <memory>
#include "../core/HudModule.h"

// vtable 0x7a8ab0, constructor 0x1b5410
class Schematica final : public HudModule {
public:
    using Loaded = sdk::Schematic;                 // loaded file
    struct Waiting { BlockPos at, local; };        // block whose chunk was not loaded
    enum Status : std::uint8_t { Right = 0, Missing = 1, Wrong = 2 };
    using States = std::vector<std::pair<std::string, std::string>>;
    struct Piece { std::size_t first = 0, count = 0; BlockPos at; std::uint8_t layer = 0; };   // vertices of a block in geometry
    struct Chunk {                                 // 16 x 16 x 16 blocks of the schematic
        std::unique_ptr<sdk::Baked> solid;         // 0x000: opaque blocks
        sdk::Mesh lines, faces;                    // 0x008, 0x280: edges and faces of the blocks to report
        std::vector<int> pieces;                   // 0x4F8
        bool rebuild = true, filled = false, recolor = true;   // 0x510, 0x511, 0x512
    };
    struct Retired { std::unique_ptr<sdk::Baked> mesh; int age = 0; };   // kept for ten frames: the graphics card may still use it
    int opacity{};                                // 0xB0
    int lastOpacity= 255;                         // 0xB4
    bool air{};                                   // 0xB8
    bool wrong{};                                 // 0xB9
    std::byte _unkBA[2]{};
    float outlineOpacity{};                       // 0xBC
    bool overlay{};                               // 0xC0
    bool lastOverlay= true;                       // 0xC1
    bool lastAir= true;                           // 0xC2
    bool lastWrong= true;                         // 0xC3
    bool lastIgnoreAir{};                         // 0xC4
    bool ignoreAir{};                             // 0xC5
    bool lastIgnoreLiquids{};                     // 0xC6
    bool ignoreLiquids{};                         // 0xC7
    Color airColor{};                             // 0xC8
    Color lastAirColor= {0, 0.47058824f, 0.84313726f, 0.3019608f}; // 0xD8
    Color wrongColor{};                           // 0xE8
    Color lastWrongColor= {1, 0, 0, 0.3019608f};  // 0xF8
    bool boundingBox{};                           // 0x108
    bool lastBoundingBox= true;                   // 0x109
    std::byte _unk10A[2]{};
    Color boxColor{};                             // 0x10C
    Color lastBoxColor= {1, 1, 1, 1};             // 0x11C
    bool shown{};                                 // 0x12C
    bool blockInfo{};                             // 0x12D
    std::byte _unk12E[2]{};
    float blockInfoScale{};                       // 0x130
    Vec2 infoSize{};                              // 0x134
    std::byte _unk13C[4]{};
    sdk::Mesh boxMesh{};                          // 0x140
    std::byte _unk148[624]{};
    sdk::Mesh portalMesh{};                       // 0x3B8
    std::byte _unk3C0[624]{};
    std::vector<std::unique_ptr<Chunk>> chunks{}; // 0x630
    std::vector<Retired> retired{};               // 0x648
    std::vector<int> portals{};                   // 0x660
    std::unique_ptr<sdk::Baked> blended = std::make_unique<sdk::Baked>(); // 0x678
    std::vector<int> drawn{};                     // 0x680
    bool sortNeeded= true;                        // 0x698
    std::byte _unk699[7]{};
    std::vector<std::uint8_t> hidden{};           // 0x6A0
    std::vector<int> blockPiece{};                // 0x6B8
    std::vector<int> liquidPiece{};               // 0x6D0
    std::vector<BlockPos> toRedraw{};             // 0x6E8
    int chunksX{};                                // 0x700
    int chunksY{};                                // 0x704
    int chunksZ{};                                // 0x708
    bool redrawAll= true;                         // 0x70C
    std::byte _unk70D[3]{};
    int lastX{};                                  // 0x710
    int lastY{};                                  // 0x714
    int lastZ{};                                  // 0x718
    int lastRot= -1;                              // 0x71C
    bool recolorAll= true;                        // 0x720
    bool portalsDirty= true;                      // 0x721
    std::byte _unk722[6]{};
    std::vector<Piece> pieces{};                  // 0x728
    sdk::Geometry geometry{};                     // 0x740
    std::future<sdk::Geometry> sorting{};         // 0x7B8
    Loaded loaded{};                              // 0x7C8
    std::vector<BlockPos> changed{};              // 0x898
    std::vector<std::uint8_t> status{};           // 0x8B0
    std::vector<Waiting> pending{};               // 0x8C8
    bool boxChanged{};                            // 0x8E0
    bool resetOnLoad{};                           // 0x8E1
    std::byte _unk8E2[2]{};
    int offsetX{};                                // 0x8E4
    int lastOffsetX{};                            // 0x8E8
    int offsetY{};                                // 0x8EC
    int lastOffsetY{};                            // 0x8F0
    int offsetZ{};                                // 0x8F4
    int lastOffsetZ{};                            // 0x8F8
    int decreaseOffsetX{};                        // 0x8FC
    int increaseOffsetX{};                        // 0x900
    int decreaseOffsetY{};                        // 0x904
    int increaseOffsetY{};                        // 0x908
    int decreaseOffsetZ{};                        // 0x90C
    int increaseOffsetZ{};                        // 0x910
    int maxWidth{};                               // 0x914
    int lastMaxWidth= -1;                         // 0x918
    int maxHeight{};                              // 0x91C
    int lastMaxHeight= -1;                        // 0x920
    int maxLength{};                              // 0x924
    int lastMaxLength= -1;                        // 0x928
    std::byte _unk92C[4]{};
    Setting* offsetXSetting{};                    // 0x930
    Setting* offsetYSetting{};                    // 0x938
    Setting* offsetZSetting{};                    // 0x940
    Setting* maxWidthSetting{};                   // 0x948
    Setting* maxHeightSetting{};                  // 0x950
    Setting* maxLengthSetting{};                  // 0x958
    bool fileRead{};                              // 0x960
    bool compared{};                              // 0x961
    std::byte _unk962[6]{};
    std::string schematicFile{};                  // 0x968
    int x{};                                      // 0x988
    int y{};                                      // 0x98C
    int z{};                                      // 0x990
    int rot{};                                    // 0x994

    Schematica();
    std::string getName() override;  // 1 0x1c2ef0
    std::string getTranslationKey() override;  // 3 0x1c3060
    void onTick() override;  // 8 0x1c4430
    void onKeyEvent(int k, bool down, bool* cancel) override;  // 10 0x1d5070
    void onEnable() override;  // 11 0x1c31f0
    void onFrame() override;  // 13 0x1c4e90
    void onRenderLevel(void* ctx) override;  // 15 0x1c5430
    void loadConfig(const Json& json) override;  // 18 0x1dc320
    void saveConfig(Json& json) override;  // 19 0x1dd350
    void onReceivePacket(void* packet, bool* cancel) override;  // 23 0x1d4e20
    void onMouseEvent(int button, bool down, bool* cancel) override;  // 31 0x1d5120
    void onControllerEvent(int button, bool down, bool* cancel) override;  // 33 0x1d5220
    void resetSettings() override;  // 37 0x1d5300
    void render() override;  // 40 0x1dacf0
    void renderInEditor(bool selected) override;  // 41 0x1dae40
    Vec2 getSize() override;  // 42 0x1dda70
    void press(int k, bool down, bool* cancel);   
    static void shift(int& offset, Setting* s, int delta);
    bool contains(BlockPos at) const;             // 0x1d4f30
    BlockPos toLocal(BlockPos at) const;          // world position -> position in the schematic
    BlockPos toWorld(BlockPos local) const;       
    std::uint8_t& statusOf(BlockPos local);       // 0x1c4cd0
    static std::uint8_t compare(const sdk::BlockView* expected, const sdk::BlockView* actual);// 0x1c4d80
    static const sdk::BlockView* loadedBlock(BlockPos at);// null until the chunk is loaded
    bool inWindow(BlockPos at) const;             // 0x1d5bb0, in the displayed part (offset and max dimensions)
    const sdk::BlockView* expectedAt(BlockPos at) const;// 0x1d62b0
    const sdk::BlockView* expectedLiquid(BlockPos at) const;// 0x1d8750
    std::optional<BlockPos> pick() const;         // 0x1d5d10, first block to report on the line of sight, within 8 blocks
    static void describe(std::vector<std::string>& lines, const std::string& title, const sdk::BlockView& b, const States& states, const States& others);// 0x1d8ea0
    std::vector<std::string> infoLines() const;   // 0x1d7210
    void drawInfo(const std::vector<std::string>& lines);// 0x1daa20
    bool openFile();                              // start of 0x1c5430: reads the file and sets the displayed part
    void retire(std::unique_ptr<sdk::Baked>& mesh);
    int rank(BlockPos at) const;                  
    static int sideOf(const Vec3* quad, BlockPos at, bool& full);// 0x1d5900: cube face this quad belongs to, -1 if none
    static void adjustPane(sdk::Geometry& part, BlockPos at);// 0x1dde80: the central post of a pane uses its edge texture
    static void adjustMoss(sdk::Geometry& part, BlockPos at);// 0x1dedf0: lifts the vertical sides off the block's edge
    void append(sdk::Geometry& part, const sdk::BlockView& block, BlockPos local, BlockPos at, bool liquid);// 0x1cd930
    void cullHidden();                            // 0x1cf520: removes faces touching a full cube
    void rebuild();                               // middle of 0x1c5430: tessellates the whole displayed part
    bool isHidden(int piece) const;               // 0x1cff30: a real block already takes the place
    std::uint8_t marked(BlockPos at) const;       // state to report, 0 outside the displayed part
    void drawEdges(BlockPos from, BlockPos to) const;// 0x1d0750
    void drawFaces(BlockPos from, BlockPos to) const;// 0x1d0e40
    void drawBox();                               // bounding box, over the whole schematic
    void take(sdk::Geometry& to, const Piece& p) const;// copies the vertices of a block
    void buildPortals();                          // 0x1d1560
    void startSort();                             // 0x1d1e20 then 0x239010, on another thread: transparent blocks
    void place(Vec3 cam) const;                   // schematic frame, relative to the camera
    void drawEntities(Vec3 cam);                  // chests, banners, heads...: drawn by the game
};
#if defined(_MSC_VER)
ODERSO_OFFSET(Schematica, opacity, 0xB0);
ODERSO_OFFSET(Schematica, lastOpacity, 0xB4);
ODERSO_OFFSET(Schematica, air, 0xB8);
ODERSO_OFFSET(Schematica, wrong, 0xB9);
ODERSO_OFFSET(Schematica, outlineOpacity, 0xBC);
ODERSO_OFFSET(Schematica, overlay, 0xC0);
ODERSO_OFFSET(Schematica, lastOverlay, 0xC1);
ODERSO_OFFSET(Schematica, lastAir, 0xC2);
ODERSO_OFFSET(Schematica, lastWrong, 0xC3);
ODERSO_OFFSET(Schematica, lastIgnoreAir, 0xC4);
ODERSO_OFFSET(Schematica, ignoreAir, 0xC5);
ODERSO_OFFSET(Schematica, lastIgnoreLiquids, 0xC6);
ODERSO_OFFSET(Schematica, ignoreLiquids, 0xC7);
ODERSO_OFFSET(Schematica, airColor, 0xC8);
ODERSO_OFFSET(Schematica, lastAirColor, 0xD8);
ODERSO_OFFSET(Schematica, wrongColor, 0xE8);
ODERSO_OFFSET(Schematica, lastWrongColor, 0xF8);
ODERSO_OFFSET(Schematica, boundingBox, 0x108);
ODERSO_OFFSET(Schematica, lastBoundingBox, 0x109);
ODERSO_OFFSET(Schematica, boxColor, 0x10C);
ODERSO_OFFSET(Schematica, lastBoxColor, 0x11C);
ODERSO_OFFSET(Schematica, shown, 0x12C);
ODERSO_OFFSET(Schematica, blockInfo, 0x12D);
ODERSO_OFFSET(Schematica, blockInfoScale, 0x130);
ODERSO_OFFSET(Schematica, infoSize, 0x134);
ODERSO_OFFSET(Schematica, boxMesh, 0x140);
ODERSO_OFFSET(Schematica, portalMesh, 0x3B8);
ODERSO_OFFSET(Schematica, chunks, 0x630);
ODERSO_OFFSET(Schematica, retired, 0x648);
ODERSO_OFFSET(Schematica, portals, 0x660);
ODERSO_OFFSET(Schematica, blended, 0x678);
ODERSO_OFFSET(Schematica, drawn, 0x680);
ODERSO_OFFSET(Schematica, sortNeeded, 0x698);
ODERSO_OFFSET(Schematica, hidden, 0x6A0);
ODERSO_OFFSET(Schematica, blockPiece, 0x6B8);
ODERSO_OFFSET(Schematica, liquidPiece, 0x6D0);
ODERSO_OFFSET(Schematica, toRedraw, 0x6E8);
ODERSO_OFFSET(Schematica, chunksX, 0x700);
ODERSO_OFFSET(Schematica, chunksY, 0x704);
ODERSO_OFFSET(Schematica, chunksZ, 0x708);
ODERSO_OFFSET(Schematica, redrawAll, 0x70C);
ODERSO_OFFSET(Schematica, lastX, 0x710);
ODERSO_OFFSET(Schematica, lastY, 0x714);
ODERSO_OFFSET(Schematica, lastZ, 0x718);
ODERSO_OFFSET(Schematica, lastRot, 0x71C);
ODERSO_OFFSET(Schematica, recolorAll, 0x720);
ODERSO_OFFSET(Schematica, portalsDirty, 0x721);
ODERSO_OFFSET(Schematica, pieces, 0x728);
ODERSO_OFFSET(Schematica, geometry, 0x740);
ODERSO_OFFSET(Schematica, sorting, 0x7B8);
ODERSO_OFFSET(Schematica, loaded, 0x7C8);
ODERSO_OFFSET(Schematica, changed, 0x898);
ODERSO_OFFSET(Schematica, status, 0x8B0);
ODERSO_OFFSET(Schematica, pending, 0x8C8);
ODERSO_OFFSET(Schematica, boxChanged, 0x8E0);
ODERSO_OFFSET(Schematica, resetOnLoad, 0x8E1);
ODERSO_OFFSET(Schematica, offsetX, 0x8E4);
ODERSO_OFFSET(Schematica, lastOffsetX, 0x8E8);
ODERSO_OFFSET(Schematica, offsetY, 0x8EC);
ODERSO_OFFSET(Schematica, lastOffsetY, 0x8F0);
ODERSO_OFFSET(Schematica, offsetZ, 0x8F4);
ODERSO_OFFSET(Schematica, lastOffsetZ, 0x8F8);
ODERSO_OFFSET(Schematica, decreaseOffsetX, 0x8FC);
ODERSO_OFFSET(Schematica, increaseOffsetX, 0x900);
ODERSO_OFFSET(Schematica, decreaseOffsetY, 0x904);
ODERSO_OFFSET(Schematica, increaseOffsetY, 0x908);
ODERSO_OFFSET(Schematica, decreaseOffsetZ, 0x90C);
ODERSO_OFFSET(Schematica, increaseOffsetZ, 0x910);
ODERSO_OFFSET(Schematica, maxWidth, 0x914);
ODERSO_OFFSET(Schematica, lastMaxWidth, 0x918);
ODERSO_OFFSET(Schematica, maxHeight, 0x91C);
ODERSO_OFFSET(Schematica, lastMaxHeight, 0x920);
ODERSO_OFFSET(Schematica, maxLength, 0x924);
ODERSO_OFFSET(Schematica, lastMaxLength, 0x928);
ODERSO_OFFSET(Schematica, offsetXSetting, 0x930);
ODERSO_OFFSET(Schematica, offsetYSetting, 0x938);
ODERSO_OFFSET(Schematica, offsetZSetting, 0x940);
ODERSO_OFFSET(Schematica, maxWidthSetting, 0x948);
ODERSO_OFFSET(Schematica, maxHeightSetting, 0x950);
ODERSO_OFFSET(Schematica, maxLengthSetting, 0x958);
ODERSO_OFFSET(Schematica, fileRead, 0x960);
ODERSO_OFFSET(Schematica, compared, 0x961);
ODERSO_OFFSET(Schematica, schematicFile, 0x968);
ODERSO_OFFSET(Schematica, x, 0x988);
ODERSO_OFFSET(Schematica, y, 0x98C);
ODERSO_OFFSET(Schematica, z, 0x990);
ODERSO_OFFSET(Schematica, rot, 0x994);
#endif
