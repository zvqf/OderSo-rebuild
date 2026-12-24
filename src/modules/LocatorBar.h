#pragma once
#include <vector>
#include "../core/HudModule.h"

// vtable 0x7ad4e0, constructor 0x2472c0
class LocatorBar final : public Module {
public:
    struct Label { std::string text; Color color; Vec2 at; bool aimed = false, waypoint = false; };   // 0x40 bytes
    struct FadingLabel { Label label; float progress = 0; bool wanted = false; };
    bool renderHeads{};                           // 0x80
    std::byte _unk81[3]{};
    float headSize{};                             // 0x84
    bool distanceScaling{};                       // 0x88
    std::byte _unk89[7]{};
    EnumSetting border{};                         // 0x90
    int borderThickness{};                        // 0xB0
    Color borderColor{};                          // 0xB4
    std::byte _unkC4[4]{};
    EnumSetting playerNames{};                    // 0xC8
    EnumSetting playerFilter{};                   // 0xE8
    std::vector<std::string> players{};           // 0x108
    bool onlyNearbyPlayers{};                     // 0x120
    bool compass{};                               // 0x121
    std::byte _unk122[2]{};
    Color compassColor{};                         // 0x124
    bool compassOutline{};                        // 0x134
    std::byte _unk135[3]{};
    Color outlineColor{};                         // 0x138
    bool coordinatesNotation{};                   // 0x148
    bool showXPBar{};                             // 0x149
    bool showWaypoints{};                         // 0x14A
    std::byte _unk14B[5]{};
    EnumSetting waypointNames{};                  // 0x150
    std::unordered_map<std::string, Label> playerLabels{}; // 0x170
    std::unordered_map<std::string, Label> waypointLabels{}; // 0x1B0
    std::unordered_map<std::string, FadingLabel> labels{}; // 0x1F0
    Vec2 barPosition{};                           // 0x230
    Vec2 barSize{};                               // 0x238
    float heading{};                              // 0x240
    std::byte _unk244[4]{};
    std::int64_t drawnAt{};                       // 0x248
    std::int64_t fadedAt{};                       // 0x250

    LocatorBar();
    std::string getName() override;  // 1 0x251ae0
    std::string getTranslationKey() override;  // 3 0x251c50
    void onFrame() override;  // 13 0x255820
    void loadConfig(const Json& json) override;  // 18 0x258180
    void saveConfig(Json& json) override;  // 19 0x25bb00
    float place(float angle) const;               
    bool wanted(const Label& l) const;            // 0x2556a0
    void drawCompass();                           // 0x255d80
    void drawWaypoints();                         // 0x256330
    void mergeLabels(const std::unordered_map<std::string, Label>& from);// 0x257930
    void drawLabels();                            // 0x257520
};
#if defined(_MSC_VER)
ODERSO_OFFSET(LocatorBar, renderHeads, 0x80);
ODERSO_OFFSET(LocatorBar, headSize, 0x84);
ODERSO_OFFSET(LocatorBar, distanceScaling, 0x88);
ODERSO_OFFSET(LocatorBar, border, 0x90);
ODERSO_OFFSET(LocatorBar, borderThickness, 0xB0);
ODERSO_OFFSET(LocatorBar, borderColor, 0xB4);
ODERSO_OFFSET(LocatorBar, playerNames, 0xC8);
ODERSO_OFFSET(LocatorBar, playerFilter, 0xE8);
ODERSO_OFFSET(LocatorBar, players, 0x108);
ODERSO_OFFSET(LocatorBar, onlyNearbyPlayers, 0x120);
ODERSO_OFFSET(LocatorBar, compass, 0x121);
ODERSO_OFFSET(LocatorBar, compassColor, 0x124);
ODERSO_OFFSET(LocatorBar, compassOutline, 0x134);
ODERSO_OFFSET(LocatorBar, outlineColor, 0x138);
ODERSO_OFFSET(LocatorBar, coordinatesNotation, 0x148);
ODERSO_OFFSET(LocatorBar, showXPBar, 0x149);
ODERSO_OFFSET(LocatorBar, showWaypoints, 0x14A);
ODERSO_OFFSET(LocatorBar, waypointNames, 0x150);
ODERSO_OFFSET(LocatorBar, playerLabels, 0x170);
ODERSO_OFFSET(LocatorBar, waypointLabels, 0x1B0);
ODERSO_OFFSET(LocatorBar, labels, 0x1F0);
ODERSO_OFFSET(LocatorBar, barPosition, 0x230);
ODERSO_OFFSET(LocatorBar, barSize, 0x238);
ODERSO_OFFSET(LocatorBar, heading, 0x240);
ODERSO_OFFSET(LocatorBar, drawnAt, 0x248);
ODERSO_OFFSET(LocatorBar, fadedAt, 0x250);
#endif
