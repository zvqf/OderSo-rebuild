#pragma once
#include <cstdint>
#include "../core/HudModule.h"

// vtable 0x7b30e0, constructor 0x347a00
class HiveUtils final : public HudModule {
public:
    struct Member { std::string name; char rank = '7'; };   // 0x28 bytes, rank = color letter
    std::string dodgedFile = "OderSoClient\\dodged.txt"; // 0xB0
    int queueDelay{};                             // 0xD0
    int dodgedelay{};                             // 0xD4
    bool autogg{};                                // 0xD8
    std::byte _unkD9[7]{};
    EnumSetting autoggMessage{};                  // 0xE0
    bool hideInfo{};                              // 0x100
    bool autorq{};                                // 0x101
    bool autododge{};                             // 0x102
    bool warn{};                                  // 0x103
    bool support{};                               // 0x104
    bool mustContainAll{};                        // 0x105
    std::byte _unk106[2]{};
    EnumSetting dodgemode{};                      // 0x108
    int countdown{};                              // 0x128
    bool closing{};                               // 0x12C
    bool requeuePending{};                        // 0x12D
    std::byte _unk12E[2]{};
    int requeueTimer{};                           // 0x130
    int retries{};                                // 0x134
    bool queueSent{};                             // 0x138
    std::byte _unk139[7]{};
    EnumSetting game{};                           // 0x140
    EnumSetting teamsize{};                       // 0x160
    bool queued{};                                // 0x180
    std::byte _unk181[7]{};
    std::vector<std::string> pendingMaps{};       // 0x188
    bool clickableInvites{};                      // 0x1A0
    std::byte _unk1A1[7]{};
    std::string inviter{};                        // 0x1A8
    int inviteStep{};                             // 0x1C8
    int mutedSounds{};                            // 0x1CC
    std::int64_t inviteTime{};                    // 0x1D0
    bool partyOverlay{};                          // 0x1D8
    bool partyOverlayIsometricHeads{};            // 0x1D9
    bool partyOverlayBackground{};                // 0x1DA
    bool partyOverlayOutline{};                   // 0x1DB
    float partyOverlaySize{};                     // 0x1DC
    float partyOverlayRoundness{};                // 0x1E0
    Color partyOverlayBackgroundColor{};          // 0x1E4
    Color partyOverlayOutlineColor{};             // 0x1F4
    std::byte _unk204[4]{};
    EnumSetting partyOverlayFont{};               // 0x208
    std::string partyLeader{};                    // 0x228
    std::vector<Member> partyMembers{};           // 0x248
    std::byte _unk260[16]{};
    Vec2 partySize{};                             // 0x270
    bool detectGame{};                            // 0x278
    std::byte _unk279[7]{};
    std::vector<std::string> dodgedMaps{};        // 0x280

    HiveUtils();
    std::string getName() override;  // 1 0x356e20
    std::string getDisplayName() override;  // 2 0x3578d0
    std::string getTranslationKey() override;  // 3 0x357a30
    void onTick() override;  // 8 0x35a1d0
    void onEnable() override;  // 11 0x357bc0
    void onDisable() override;  // 12 0x357ec0
    void onFrame() override;  // 13 0x35a9f0
    void loadConfig(const Json& json) override;  // 18 0x35d4f0
    void onReceivePacket(void* packet, bool* cancel) override;  // 23 0x35ad60
    bool vf35() override;  // 35 0x67ae0
    void initPosition() override;  // 39 0x35ff10
    void render() override;  // 40 0x35ff50
    void renderInEditor(bool selected) override;  // 41 0x360aa0
    Vec2 getSize() override;  // 42 0x3620d0
    void sendQueue(const std::string& command);   // 0x357ed0, CommandRequest packet (0x4D)
    void requeueGame(bool hasLastGame);           // 0x343750
    static std::string rankedName(const Member& m);// 0x360de0
    void drawPartyBackground(Vec2 at);            // 0x361d70
    void drawParty(const std::string& leader, const std::vector<Member>& members);// 0x360050
    static bool inLobby();                        // 0x359e80 and 0x343320: the hub's pet egg is in the hotbar
    bool searchPlayers(bool leave);               // 0x358480: looks in the lobby for the players of the list
    bool answerInvite(void* packet);              // 0x35baf0: picks the button of the invitation to a private server
};
#if defined(_MSC_VER)
ODERSO_OFFSET(HiveUtils, dodgedFile, 0xB0);
ODERSO_OFFSET(HiveUtils, queueDelay, 0xD0);
ODERSO_OFFSET(HiveUtils, dodgedelay, 0xD4);
ODERSO_OFFSET(HiveUtils, autogg, 0xD8);
ODERSO_OFFSET(HiveUtils, autoggMessage, 0xE0);
ODERSO_OFFSET(HiveUtils, hideInfo, 0x100);
ODERSO_OFFSET(HiveUtils, autorq, 0x101);
ODERSO_OFFSET(HiveUtils, autododge, 0x102);
ODERSO_OFFSET(HiveUtils, warn, 0x103);
ODERSO_OFFSET(HiveUtils, support, 0x104);
ODERSO_OFFSET(HiveUtils, mustContainAll, 0x105);
ODERSO_OFFSET(HiveUtils, dodgemode, 0x108);
ODERSO_OFFSET(HiveUtils, countdown, 0x128);
ODERSO_OFFSET(HiveUtils, closing, 0x12C);
ODERSO_OFFSET(HiveUtils, requeuePending, 0x12D);
ODERSO_OFFSET(HiveUtils, requeueTimer, 0x130);
ODERSO_OFFSET(HiveUtils, retries, 0x134);
ODERSO_OFFSET(HiveUtils, queueSent, 0x138);
ODERSO_OFFSET(HiveUtils, game, 0x140);
ODERSO_OFFSET(HiveUtils, teamsize, 0x160);
ODERSO_OFFSET(HiveUtils, queued, 0x180);
ODERSO_OFFSET(HiveUtils, pendingMaps, 0x188);
ODERSO_OFFSET(HiveUtils, clickableInvites, 0x1A0);
ODERSO_OFFSET(HiveUtils, inviter, 0x1A8);
ODERSO_OFFSET(HiveUtils, inviteStep, 0x1C8);
ODERSO_OFFSET(HiveUtils, mutedSounds, 0x1CC);
ODERSO_OFFSET(HiveUtils, inviteTime, 0x1D0);
ODERSO_OFFSET(HiveUtils, partyOverlay, 0x1D8);
ODERSO_OFFSET(HiveUtils, partyOverlayIsometricHeads, 0x1D9);
ODERSO_OFFSET(HiveUtils, partyOverlayBackground, 0x1DA);
ODERSO_OFFSET(HiveUtils, partyOverlayOutline, 0x1DB);
ODERSO_OFFSET(HiveUtils, partyOverlaySize, 0x1DC);
ODERSO_OFFSET(HiveUtils, partyOverlayRoundness, 0x1E0);
ODERSO_OFFSET(HiveUtils, partyOverlayBackgroundColor, 0x1E4);
ODERSO_OFFSET(HiveUtils, partyOverlayOutlineColor, 0x1F4);
ODERSO_OFFSET(HiveUtils, partyOverlayFont, 0x208);
ODERSO_OFFSET(HiveUtils, partyLeader, 0x228);
ODERSO_OFFSET(HiveUtils, partyMembers, 0x248);
ODERSO_OFFSET(HiveUtils, partySize, 0x270);
ODERSO_OFFSET(HiveUtils, detectGame, 0x278);
ODERSO_OFFSET(HiveUtils, dodgedMaps, 0x280);
#endif
