#pragma once
#include "../core/HudModule.h"

// vtable 0x7b2fa0, constructor 0x2ece60
class HiveMapAvoider final : public Module {
public:
    bool requeue{};                               // 0x80
    bool snowballance{};                          // 0x81
    bool balance{};                               // 0x82
    bool baroque{};                               // 0x83
    bool crypt{};                                 // 0x84
    bool europa{};                                // 0x85
    bool gingerbreadTown{};                       // 0x86
    bool grove{};                                 // 0x87
    bool ivory{};                                 // 0x88
    bool monastery{};                             // 0x89
    bool icePillars{};                            // 0x8A
    bool pillars{};                               // 0x8B
    bool turmoil{};                               // 0x8C
    bool village{};                               // 0x8D
    bool violetKeep{};                            // 0x8E
    bool volcano{};                               // 0x8F
    bool wildWood{};                              // 0x90
    bool woodpine{};                              // 0x91
    bool anora{};                                 // 0x92
    bool burgundy{};                              // 0x93
    bool cabin{};                                 // 0x94
    bool frio{};                                  // 0x95
    bool calor{};                                 // 0x96
    bool capacity{};                              // 0x97
    bool dynasty{};                               // 0x98
    bool elfTown{};                               // 0x99
    bool galactic{};                              // 0x9A
    bool meadow{};                                // 0x9B
    bool ruby{};                                  // 0x9C
    bool sanctuary{};                             // 0x9D
    bool stranded{};                              // 0x9E
    bool spooktopia{};                            // 0x9F
    bool utopia{};                                // 0xA0
    bool alpine{};                                // 0xA1
    bool amsterdam{};                             // 0xA2
    bool armada{};                                // 0xA3
    bool bazaar{};                                // 0xA4
    bool harvest{};                               // 0xA5
    bool beyond{};                                // 0xA6
    bool campsite{};                              // 0xA7
    bool snowCastle{};                            // 0xA8
    bool castle{};                                // 0xA9
    bool festiveForest{};                         // 0xAA
    bool flourish{};                              // 0xAB
    bool flowerPots{};                            // 0xAC
    bool spellbrook{};                            // 0xAD
    bool snowfallCity{};                          // 0xAE
    bool sunsetCity{};                            // 0xAF
    bool temple{};                                // 0xB0
    bool gardens{};                               // 0xB1
    bool monument{};                              // 0xB2
    bool rockyHeights{};                          // 0xB3
    bool shrine{};                                // 0xB4
    bool skyKingdom{};                            // 0xB5
    bool timber{};                                // 0xB6
    bool jungle{};                                // 0xB7
    bool wintergrove{};                           // 0xB8
    bool aero{};                                  // 0xB9
    bool beehive{};                               // 0xBA
    bool brutaxis{};                              // 0xBB
    bool castle2{};                               // 0xBC
    bool facility{};                              // 0xBD
    bool festive{};                               // 0xBE
    bool haunted{};                               // 0xBF
    bool igloo{};                                 // 0xC0
    bool library{};                               // 0xC1
    bool lighthouse{};                            // 0xC2
    bool mushroom{};                              // 0xC3
    bool trickOrTreat{};                          // 0xC4
    bool neighborhood{};                          // 0xC5
    bool oceanic{};                               // 0xC6
    bool sandstorm{};                             // 0xC7
    bool sprout{};                                // 0xC8
    bool swayBells{};                             // 0xC9
    bool sway{};                                  // 0xCA
    bool treeStump{};                             // 0xCB
    bool turris{};                                // 0xCC
    bool warped{};                                // 0xCD
    bool ablaze{};                                // 0xCE
    bool amulet{};                                // 0xCF
    bool atlantis{};                              // 0xD0
    bool belfry{};                                // 0xD1
    bool cityscape{};                             // 0xD2
    bool eggs{};                                  // 0xD3
    bool enigma{};                                // 0xD4
    bool fairyGarden{};                           // 0xD5
    bool fairytaleForest{};                       // 0xD6
    bool farmhouse{};                             // 0xD7
    bool gates{};                                 // 0xD8
    bool mithriller{};                            // 0xD9
    bool mithril{};                               // 0xDA
    bool northPole{};                             // 0xDB
    bool oasis{};                                 // 0xDC
    bool orangewood{};                            // 0xDD
    bool presentFactory{};                        // 0xDE
    bool resurrected{};                           // 0xDF
    bool stranded2{};                             // 0xE0
    bool vineyard{};                              // 0xE1
    bool whirlwood{};                             // 0xE2
    bool spring{};                                // 0xE3
    bool summer{};                                // 0xE4
    bool winter{};                                // 0xE5
    bool autumn{};                                // 0xE6
    bool cobalt{};                                // 0xE7
    bool coven{};                                 // 0xE8
    bool cyberspace{};                            // 0xE9
    bool gingerbread{};                           // 0xEA
    bool grove2{};                                // 0xEB
    bool hangingGardens{};                        // 0xEC
    bool o2{};                                    // 0xED
    bool pirates{};                               // 0xEE
    bool prisma{};                                // 0xEF
    bool quantum{};                               // 0xF0
    bool rome{};                                  // 0xF1
    bool ruins{};                                 // 0xF2
    bool serrano{};                               // 0xF3
    bool summerCoast{};                           // 0xF4
    bool temple2{};                               // 0xF5
    bool monsterLabs{};                           // 0xF6
    bool teslaLabs{};                             // 0xF7
    bool tropical{};                              // 0xF8
    bool sg4{};                                   // 0xF9
    bool flurry{};                                // 0xFA
    bool blossom{};                               // 0xFB
    bool cursedKingdom{};                         // 0xFC
    bool fallenKingdom{};                         // 0xFD
    bool flashpoint{};                            // 0xFE
    bool mobius{};                                // 0xFF
    bool winterwood{};                            // 0x100
    bool northwood{};                             // 0x101
    bool vista{};                                 // 0x102
    bool backrooms{};                             // 0x103
    bool castleTown{};                            // 0x104
    bool chroma{};                                // 0x105
    bool esoHotel{};                              // 0x106
    bool fairyGarden2{};                          // 0x107
    bool manor{};                                 // 0x108
    bool museum{};                                // 0x109
    bool nectarLake{};                            // 0x10A
    bool officeParty{};                           // 0x10B
    bool office{};                                // 0x10C
    bool pigment{};                               // 0x10D
    bool remnants{};                              // 0x10E
    bool spaceship{};                             // 0x10F
    bool ghostHouse{};                            // 0x110
    bool toyHouse{};                              // 0x111
    bool village2{};                              // 0x112
    bool warehouse{};                             // 0x113
    bool witchSchool{};                           // 0x114
    bool cave{};                                  // 0x115
    bool flora{};                                 // 0x116
    bool gardens2{};                              // 0x117
    bool snowCity{};                              // 0x118
    bool metropolis{};                            // 0x119
    bool primus{};                                // 0x11A
    bool prison{};                                // 0x11B
    bool relic{};                                 // 0x11C
    bool school{};                                // 0x11D
    bool seaside{};                               // 0x11E
    bool steampunk{};                             // 0x11F
    bool snowfall{};                              // 0x120
    bool subzero{};                               // 0x121
    bool survival{};                              // 0x122
    bool synthwave{};                             // 0x123
    bool temple3{};                               // 0x124
    bool terminal{};                              // 0x125
    bool tokai{};                                 // 0x126
    bool presents{};                              // 0x127
    bool toys{};                                  // 0x128
    bool venice{};                                // 0x129
    bool viaduct{};                               // 0x12A
    bool village3{};                              // 0x12B
    bool western{};                               // 0x12C
    bool zoo{};                                   // 0x12D
    bool abyss{};                                 // 0x12E
    bool evergreen{};                             // 0x12F
    bool flowers{};                               // 0x130
    bool forgottenValley{};                       // 0x131
    bool room{};                                  // 0x132
    bool snowyPeaks{};                            // 0x133
    bool underwater{};                            // 0x134
    bool verdant{};                               // 0x135
    bool altara{};                                // 0x136
    bool ashram{};                                // 0x137
    bool campsite2{};                             // 0x138
    bool empire{};                                // 0x139
    bool lago{};                                  // 0x13A
    bool lunala{};                                // 0x13B
    bool mall{};                                  // 0x13C
    bool oryx{};                                  // 0x13D
    bool pirateSParadise{};                       // 0x13E
    bool prismaris{};                             // 0x13F
    bool prosperity{};                            // 0x140
    bool solarscape{};                            // 0x141
    bool unearth{};                               // 0x142
    bool valley{};                                // 0x143
    bool cityClassic{};                           // 0x144
    bool cityOverhead{};                          // 0x145
    bool cityTunnel{};                            // 0x146
    bool colosseumColumn{};                       // 0x147
    bool colosseumPergola{};                      // 0x148
    bool colosseumTemple{};                       // 0x149
    bool cubicArches{};                           // 0x14A
    bool cubicGap{};                              // 0x14B
    bool cubicPlatforms{};                        // 0x14C
    bool technoDiverge{};                         // 0x14D
    bool technoTiered{};                          // 0x14E
    bool technoZoid{};                            // 0x14F
    bool azure{};                                 // 0x150
    bool cave2{};                                 // 0x151
    bool downtown{};                              // 0x152
    bool gingerbread2{};                          // 0x153
    bool icyOutpost{};                            // 0x154
    bool theInferna{};                            // 0x155
    bool northPole2{};                            // 0x156
    bool palace{};                                // 0x157
    bool town{};                                  // 0x158
    bool western2{};                              // 0x159
    bool workshop{};                              // 0x15A
    bool apartments{};                            // 0x15B
    bool beanstalk{};                             // 0x15C
    bool beehive2{};                              // 0x15D
    bool circuitBoard{};                          // 0x15E
    bool clockwork{};                             // 0x15F
    bool concrete{};                              // 0x160
    bool cyberpunk{};                             // 0x161
    bool daisies{};                               // 0x162
    bool data{};                                  // 0x163
    bool depths{};                                // 0x164
    bool dimensions{};                            // 0x165
    bool dungeon{};                               // 0x166
    bool geometric{};                             // 0x167
    bool glitched{};                              // 0x168
    bool groovy{};                                // 0x169
    bool jungle2{};                               // 0x16A
    bool labyrinth{};                             // 0x16B
    bool lava{};                                  // 0x16C
    bool lilypads{};                              // 0x16D
    bool newOrleans{};                            // 0x16E
    bool pixels{};                                // 0x16F
    bool postOffice{};                            // 0x170
    bool roadTrip{};                              // 0x171
    bool shantyTown{};                            // 0x172
    bool shapes{};                                // 0x173
    bool shelves{};                               // 0x174
    bool shrine2{};                               // 0x175
    bool space{};                                 // 0x176
    bool stainedGlass{};                          // 0x177
    bool stairs{};                                // 0x178
    bool tomes{};                                 // 0x179
    bool toxic{};                                 // 0x17A
    bool triangles{};                             // 0x17B
    bool twisted{};                               // 0x17C
    bool underTheSea{};                           // 0x17D
    bool boardwalk{};                             // 0x17E
    bool office2{};                               // 0x17F
    bool chime{};                                 // 0x180
    bool chinaTown{};                             // 0x181
    bool construction{};                          // 0x182
    bool facility2{};                             // 0x183
    bool goldrush{};                              // 0x184
    bool hacienda{};                              // 0x185
    bool harborstead{};                           // 0x186
    bool harvest2{};                              // 0x187
    bool hospital{};                              // 0x188
    bool humbugStreet{};                          // 0x189
    bool kingston{};                              // 0x18A
    bool madhouse{};                              // 0x18B
    bool nexusCity{};                             // 0x18C
    bool plasma{};                                // 0x18D
    bool pripyat{};                               // 0x18E
    bool sunsetTerrace{};                         // 0x18F
    bool spookavera{};                            // 0x190
    bool talavera{};                              // 0x191
    bool townSquare{};                            // 0x192
    bool tropica{};                               // 0x193
    bool tuscany{};                               // 0x194
    bool winterFair{};                            // 0x195
    bool warpPending{};                           // 0x196
    bool requeuePending{};                        // 0x197
    int requeueTimer{};                           // 0x198
    int requeueDelay{};                           // 0x19C
    EnumSetting game{};                           // 0x1A0
    EnumSetting teamsize{};                       // 0x1C0

    HiveMapAvoider();
    std::string getName() override;  // 1 0x341be0
    std::string getTranslationKey() override;  // 3 0x341c20
    void onTick() override;  // 8 0x342560
    void onEnable() override;  // 11 0x341db0
    void onReceivePacket(void* packet, bool* cancel) override;  // 23 0x346e30
};
#if defined(_MSC_VER)
ODERSO_OFFSET(HiveMapAvoider, requeue, 0x80);
ODERSO_OFFSET(HiveMapAvoider, snowballance, 0x81);
ODERSO_OFFSET(HiveMapAvoider, balance, 0x82);
ODERSO_OFFSET(HiveMapAvoider, baroque, 0x83);
ODERSO_OFFSET(HiveMapAvoider, crypt, 0x84);
ODERSO_OFFSET(HiveMapAvoider, europa, 0x85);
ODERSO_OFFSET(HiveMapAvoider, gingerbreadTown, 0x86);
ODERSO_OFFSET(HiveMapAvoider, grove, 0x87);
ODERSO_OFFSET(HiveMapAvoider, ivory, 0x88);
ODERSO_OFFSET(HiveMapAvoider, monastery, 0x89);
ODERSO_OFFSET(HiveMapAvoider, icePillars, 0x8A);
ODERSO_OFFSET(HiveMapAvoider, pillars, 0x8B);
ODERSO_OFFSET(HiveMapAvoider, turmoil, 0x8C);
ODERSO_OFFSET(HiveMapAvoider, village, 0x8D);
ODERSO_OFFSET(HiveMapAvoider, violetKeep, 0x8E);
ODERSO_OFFSET(HiveMapAvoider, volcano, 0x8F);
ODERSO_OFFSET(HiveMapAvoider, wildWood, 0x90);
ODERSO_OFFSET(HiveMapAvoider, woodpine, 0x91);
ODERSO_OFFSET(HiveMapAvoider, anora, 0x92);
ODERSO_OFFSET(HiveMapAvoider, burgundy, 0x93);
ODERSO_OFFSET(HiveMapAvoider, cabin, 0x94);
ODERSO_OFFSET(HiveMapAvoider, frio, 0x95);
ODERSO_OFFSET(HiveMapAvoider, calor, 0x96);
ODERSO_OFFSET(HiveMapAvoider, capacity, 0x97);
ODERSO_OFFSET(HiveMapAvoider, dynasty, 0x98);
ODERSO_OFFSET(HiveMapAvoider, elfTown, 0x99);
ODERSO_OFFSET(HiveMapAvoider, galactic, 0x9A);
ODERSO_OFFSET(HiveMapAvoider, meadow, 0x9B);
ODERSO_OFFSET(HiveMapAvoider, ruby, 0x9C);
ODERSO_OFFSET(HiveMapAvoider, sanctuary, 0x9D);
ODERSO_OFFSET(HiveMapAvoider, stranded, 0x9E);
ODERSO_OFFSET(HiveMapAvoider, spooktopia, 0x9F);
ODERSO_OFFSET(HiveMapAvoider, utopia, 0xA0);
ODERSO_OFFSET(HiveMapAvoider, alpine, 0xA1);
ODERSO_OFFSET(HiveMapAvoider, amsterdam, 0xA2);
ODERSO_OFFSET(HiveMapAvoider, armada, 0xA3);
ODERSO_OFFSET(HiveMapAvoider, bazaar, 0xA4);
ODERSO_OFFSET(HiveMapAvoider, harvest, 0xA5);
ODERSO_OFFSET(HiveMapAvoider, beyond, 0xA6);
ODERSO_OFFSET(HiveMapAvoider, campsite, 0xA7);
ODERSO_OFFSET(HiveMapAvoider, snowCastle, 0xA8);
ODERSO_OFFSET(HiveMapAvoider, castle, 0xA9);
ODERSO_OFFSET(HiveMapAvoider, festiveForest, 0xAA);
ODERSO_OFFSET(HiveMapAvoider, flourish, 0xAB);
ODERSO_OFFSET(HiveMapAvoider, flowerPots, 0xAC);
ODERSO_OFFSET(HiveMapAvoider, spellbrook, 0xAD);
ODERSO_OFFSET(HiveMapAvoider, snowfallCity, 0xAE);
ODERSO_OFFSET(HiveMapAvoider, sunsetCity, 0xAF);
ODERSO_OFFSET(HiveMapAvoider, temple, 0xB0);
ODERSO_OFFSET(HiveMapAvoider, gardens, 0xB1);
ODERSO_OFFSET(HiveMapAvoider, monument, 0xB2);
ODERSO_OFFSET(HiveMapAvoider, rockyHeights, 0xB3);
ODERSO_OFFSET(HiveMapAvoider, shrine, 0xB4);
ODERSO_OFFSET(HiveMapAvoider, skyKingdom, 0xB5);
ODERSO_OFFSET(HiveMapAvoider, timber, 0xB6);
ODERSO_OFFSET(HiveMapAvoider, jungle, 0xB7);
ODERSO_OFFSET(HiveMapAvoider, wintergrove, 0xB8);
ODERSO_OFFSET(HiveMapAvoider, aero, 0xB9);
ODERSO_OFFSET(HiveMapAvoider, beehive, 0xBA);
ODERSO_OFFSET(HiveMapAvoider, brutaxis, 0xBB);
ODERSO_OFFSET(HiveMapAvoider, castle2, 0xBC);
ODERSO_OFFSET(HiveMapAvoider, facility, 0xBD);
ODERSO_OFFSET(HiveMapAvoider, festive, 0xBE);
ODERSO_OFFSET(HiveMapAvoider, haunted, 0xBF);
ODERSO_OFFSET(HiveMapAvoider, igloo, 0xC0);
ODERSO_OFFSET(HiveMapAvoider, library, 0xC1);
ODERSO_OFFSET(HiveMapAvoider, lighthouse, 0xC2);
ODERSO_OFFSET(HiveMapAvoider, mushroom, 0xC3);
ODERSO_OFFSET(HiveMapAvoider, trickOrTreat, 0xC4);
ODERSO_OFFSET(HiveMapAvoider, neighborhood, 0xC5);
ODERSO_OFFSET(HiveMapAvoider, oceanic, 0xC6);
ODERSO_OFFSET(HiveMapAvoider, sandstorm, 0xC7);
ODERSO_OFFSET(HiveMapAvoider, sprout, 0xC8);
ODERSO_OFFSET(HiveMapAvoider, swayBells, 0xC9);
ODERSO_OFFSET(HiveMapAvoider, sway, 0xCA);
ODERSO_OFFSET(HiveMapAvoider, treeStump, 0xCB);
ODERSO_OFFSET(HiveMapAvoider, turris, 0xCC);
ODERSO_OFFSET(HiveMapAvoider, warped, 0xCD);
ODERSO_OFFSET(HiveMapAvoider, ablaze, 0xCE);
ODERSO_OFFSET(HiveMapAvoider, amulet, 0xCF);
ODERSO_OFFSET(HiveMapAvoider, atlantis, 0xD0);
ODERSO_OFFSET(HiveMapAvoider, belfry, 0xD1);
ODERSO_OFFSET(HiveMapAvoider, cityscape, 0xD2);
ODERSO_OFFSET(HiveMapAvoider, eggs, 0xD3);
ODERSO_OFFSET(HiveMapAvoider, enigma, 0xD4);
ODERSO_OFFSET(HiveMapAvoider, fairyGarden, 0xD5);
ODERSO_OFFSET(HiveMapAvoider, fairytaleForest, 0xD6);
ODERSO_OFFSET(HiveMapAvoider, farmhouse, 0xD7);
ODERSO_OFFSET(HiveMapAvoider, gates, 0xD8);
ODERSO_OFFSET(HiveMapAvoider, mithriller, 0xD9);
ODERSO_OFFSET(HiveMapAvoider, mithril, 0xDA);
ODERSO_OFFSET(HiveMapAvoider, northPole, 0xDB);
ODERSO_OFFSET(HiveMapAvoider, oasis, 0xDC);
ODERSO_OFFSET(HiveMapAvoider, orangewood, 0xDD);
ODERSO_OFFSET(HiveMapAvoider, presentFactory, 0xDE);
ODERSO_OFFSET(HiveMapAvoider, resurrected, 0xDF);
ODERSO_OFFSET(HiveMapAvoider, stranded2, 0xE0);
ODERSO_OFFSET(HiveMapAvoider, vineyard, 0xE1);
ODERSO_OFFSET(HiveMapAvoider, whirlwood, 0xE2);
ODERSO_OFFSET(HiveMapAvoider, spring, 0xE3);
ODERSO_OFFSET(HiveMapAvoider, summer, 0xE4);
ODERSO_OFFSET(HiveMapAvoider, winter, 0xE5);
ODERSO_OFFSET(HiveMapAvoider, autumn, 0xE6);
ODERSO_OFFSET(HiveMapAvoider, cobalt, 0xE7);
ODERSO_OFFSET(HiveMapAvoider, coven, 0xE8);
ODERSO_OFFSET(HiveMapAvoider, cyberspace, 0xE9);
ODERSO_OFFSET(HiveMapAvoider, gingerbread, 0xEA);
ODERSO_OFFSET(HiveMapAvoider, grove2, 0xEB);
ODERSO_OFFSET(HiveMapAvoider, hangingGardens, 0xEC);
ODERSO_OFFSET(HiveMapAvoider, o2, 0xED);
ODERSO_OFFSET(HiveMapAvoider, pirates, 0xEE);
ODERSO_OFFSET(HiveMapAvoider, prisma, 0xEF);
ODERSO_OFFSET(HiveMapAvoider, quantum, 0xF0);
ODERSO_OFFSET(HiveMapAvoider, rome, 0xF1);
ODERSO_OFFSET(HiveMapAvoider, ruins, 0xF2);
ODERSO_OFFSET(HiveMapAvoider, serrano, 0xF3);
ODERSO_OFFSET(HiveMapAvoider, summerCoast, 0xF4);
ODERSO_OFFSET(HiveMapAvoider, temple2, 0xF5);
ODERSO_OFFSET(HiveMapAvoider, monsterLabs, 0xF6);
ODERSO_OFFSET(HiveMapAvoider, teslaLabs, 0xF7);
ODERSO_OFFSET(HiveMapAvoider, tropical, 0xF8);
ODERSO_OFFSET(HiveMapAvoider, sg4, 0xF9);
ODERSO_OFFSET(HiveMapAvoider, flurry, 0xFA);
ODERSO_OFFSET(HiveMapAvoider, blossom, 0xFB);
ODERSO_OFFSET(HiveMapAvoider, cursedKingdom, 0xFC);
ODERSO_OFFSET(HiveMapAvoider, fallenKingdom, 0xFD);
ODERSO_OFFSET(HiveMapAvoider, flashpoint, 0xFE);
ODERSO_OFFSET(HiveMapAvoider, mobius, 0xFF);
ODERSO_OFFSET(HiveMapAvoider, winterwood, 0x100);
ODERSO_OFFSET(HiveMapAvoider, northwood, 0x101);
ODERSO_OFFSET(HiveMapAvoider, vista, 0x102);
ODERSO_OFFSET(HiveMapAvoider, backrooms, 0x103);
ODERSO_OFFSET(HiveMapAvoider, castleTown, 0x104);
ODERSO_OFFSET(HiveMapAvoider, chroma, 0x105);
ODERSO_OFFSET(HiveMapAvoider, esoHotel, 0x106);
ODERSO_OFFSET(HiveMapAvoider, fairyGarden2, 0x107);
ODERSO_OFFSET(HiveMapAvoider, manor, 0x108);
ODERSO_OFFSET(HiveMapAvoider, museum, 0x109);
ODERSO_OFFSET(HiveMapAvoider, nectarLake, 0x10A);
ODERSO_OFFSET(HiveMapAvoider, officeParty, 0x10B);
ODERSO_OFFSET(HiveMapAvoider, office, 0x10C);
ODERSO_OFFSET(HiveMapAvoider, pigment, 0x10D);
ODERSO_OFFSET(HiveMapAvoider, remnants, 0x10E);
ODERSO_OFFSET(HiveMapAvoider, spaceship, 0x10F);
ODERSO_OFFSET(HiveMapAvoider, ghostHouse, 0x110);
ODERSO_OFFSET(HiveMapAvoider, toyHouse, 0x111);
ODERSO_OFFSET(HiveMapAvoider, village2, 0x112);
ODERSO_OFFSET(HiveMapAvoider, warehouse, 0x113);
ODERSO_OFFSET(HiveMapAvoider, witchSchool, 0x114);
ODERSO_OFFSET(HiveMapAvoider, cave, 0x115);
ODERSO_OFFSET(HiveMapAvoider, flora, 0x116);
ODERSO_OFFSET(HiveMapAvoider, gardens2, 0x117);
ODERSO_OFFSET(HiveMapAvoider, snowCity, 0x118);
ODERSO_OFFSET(HiveMapAvoider, metropolis, 0x119);
ODERSO_OFFSET(HiveMapAvoider, primus, 0x11A);
ODERSO_OFFSET(HiveMapAvoider, prison, 0x11B);
ODERSO_OFFSET(HiveMapAvoider, relic, 0x11C);
ODERSO_OFFSET(HiveMapAvoider, school, 0x11D);
ODERSO_OFFSET(HiveMapAvoider, seaside, 0x11E);
ODERSO_OFFSET(HiveMapAvoider, steampunk, 0x11F);
ODERSO_OFFSET(HiveMapAvoider, snowfall, 0x120);
ODERSO_OFFSET(HiveMapAvoider, subzero, 0x121);
ODERSO_OFFSET(HiveMapAvoider, survival, 0x122);
ODERSO_OFFSET(HiveMapAvoider, synthwave, 0x123);
ODERSO_OFFSET(HiveMapAvoider, temple3, 0x124);
ODERSO_OFFSET(HiveMapAvoider, terminal, 0x125);
ODERSO_OFFSET(HiveMapAvoider, tokai, 0x126);
ODERSO_OFFSET(HiveMapAvoider, presents, 0x127);
ODERSO_OFFSET(HiveMapAvoider, toys, 0x128);
ODERSO_OFFSET(HiveMapAvoider, venice, 0x129);
ODERSO_OFFSET(HiveMapAvoider, viaduct, 0x12A);
ODERSO_OFFSET(HiveMapAvoider, village3, 0x12B);
ODERSO_OFFSET(HiveMapAvoider, western, 0x12C);
ODERSO_OFFSET(HiveMapAvoider, zoo, 0x12D);
ODERSO_OFFSET(HiveMapAvoider, abyss, 0x12E);
ODERSO_OFFSET(HiveMapAvoider, evergreen, 0x12F);
ODERSO_OFFSET(HiveMapAvoider, flowers, 0x130);
ODERSO_OFFSET(HiveMapAvoider, forgottenValley, 0x131);
ODERSO_OFFSET(HiveMapAvoider, room, 0x132);
ODERSO_OFFSET(HiveMapAvoider, snowyPeaks, 0x133);
ODERSO_OFFSET(HiveMapAvoider, underwater, 0x134);
ODERSO_OFFSET(HiveMapAvoider, verdant, 0x135);
ODERSO_OFFSET(HiveMapAvoider, altara, 0x136);
ODERSO_OFFSET(HiveMapAvoider, ashram, 0x137);
ODERSO_OFFSET(HiveMapAvoider, campsite2, 0x138);
ODERSO_OFFSET(HiveMapAvoider, empire, 0x139);
ODERSO_OFFSET(HiveMapAvoider, lago, 0x13A);
ODERSO_OFFSET(HiveMapAvoider, lunala, 0x13B);
ODERSO_OFFSET(HiveMapAvoider, mall, 0x13C);
ODERSO_OFFSET(HiveMapAvoider, oryx, 0x13D);
ODERSO_OFFSET(HiveMapAvoider, pirateSParadise, 0x13E);
ODERSO_OFFSET(HiveMapAvoider, prismaris, 0x13F);
ODERSO_OFFSET(HiveMapAvoider, prosperity, 0x140);
ODERSO_OFFSET(HiveMapAvoider, solarscape, 0x141);
ODERSO_OFFSET(HiveMapAvoider, unearth, 0x142);
ODERSO_OFFSET(HiveMapAvoider, valley, 0x143);
ODERSO_OFFSET(HiveMapAvoider, cityClassic, 0x144);
ODERSO_OFFSET(HiveMapAvoider, cityOverhead, 0x145);
ODERSO_OFFSET(HiveMapAvoider, cityTunnel, 0x146);
ODERSO_OFFSET(HiveMapAvoider, colosseumColumn, 0x147);
ODERSO_OFFSET(HiveMapAvoider, colosseumPergola, 0x148);
ODERSO_OFFSET(HiveMapAvoider, colosseumTemple, 0x149);
ODERSO_OFFSET(HiveMapAvoider, cubicArches, 0x14A);
ODERSO_OFFSET(HiveMapAvoider, cubicGap, 0x14B);
ODERSO_OFFSET(HiveMapAvoider, cubicPlatforms, 0x14C);
ODERSO_OFFSET(HiveMapAvoider, technoDiverge, 0x14D);
ODERSO_OFFSET(HiveMapAvoider, technoTiered, 0x14E);
ODERSO_OFFSET(HiveMapAvoider, technoZoid, 0x14F);
ODERSO_OFFSET(HiveMapAvoider, azure, 0x150);
ODERSO_OFFSET(HiveMapAvoider, cave2, 0x151);
ODERSO_OFFSET(HiveMapAvoider, downtown, 0x152);
ODERSO_OFFSET(HiveMapAvoider, gingerbread2, 0x153);
ODERSO_OFFSET(HiveMapAvoider, icyOutpost, 0x154);
ODERSO_OFFSET(HiveMapAvoider, theInferna, 0x155);
ODERSO_OFFSET(HiveMapAvoider, northPole2, 0x156);
ODERSO_OFFSET(HiveMapAvoider, palace, 0x157);
ODERSO_OFFSET(HiveMapAvoider, town, 0x158);
ODERSO_OFFSET(HiveMapAvoider, western2, 0x159);
ODERSO_OFFSET(HiveMapAvoider, workshop, 0x15A);
ODERSO_OFFSET(HiveMapAvoider, apartments, 0x15B);
ODERSO_OFFSET(HiveMapAvoider, beanstalk, 0x15C);
ODERSO_OFFSET(HiveMapAvoider, beehive2, 0x15D);
ODERSO_OFFSET(HiveMapAvoider, circuitBoard, 0x15E);
ODERSO_OFFSET(HiveMapAvoider, clockwork, 0x15F);
ODERSO_OFFSET(HiveMapAvoider, concrete, 0x160);
ODERSO_OFFSET(HiveMapAvoider, cyberpunk, 0x161);
ODERSO_OFFSET(HiveMapAvoider, daisies, 0x162);
ODERSO_OFFSET(HiveMapAvoider, data, 0x163);
ODERSO_OFFSET(HiveMapAvoider, depths, 0x164);
ODERSO_OFFSET(HiveMapAvoider, dimensions, 0x165);
ODERSO_OFFSET(HiveMapAvoider, dungeon, 0x166);
ODERSO_OFFSET(HiveMapAvoider, geometric, 0x167);
ODERSO_OFFSET(HiveMapAvoider, glitched, 0x168);
ODERSO_OFFSET(HiveMapAvoider, groovy, 0x169);
ODERSO_OFFSET(HiveMapAvoider, jungle2, 0x16A);
ODERSO_OFFSET(HiveMapAvoider, labyrinth, 0x16B);
ODERSO_OFFSET(HiveMapAvoider, lava, 0x16C);
ODERSO_OFFSET(HiveMapAvoider, lilypads, 0x16D);
ODERSO_OFFSET(HiveMapAvoider, newOrleans, 0x16E);
ODERSO_OFFSET(HiveMapAvoider, pixels, 0x16F);
ODERSO_OFFSET(HiveMapAvoider, postOffice, 0x170);
ODERSO_OFFSET(HiveMapAvoider, roadTrip, 0x171);
ODERSO_OFFSET(HiveMapAvoider, shantyTown, 0x172);
ODERSO_OFFSET(HiveMapAvoider, shapes, 0x173);
ODERSO_OFFSET(HiveMapAvoider, shelves, 0x174);
ODERSO_OFFSET(HiveMapAvoider, shrine2, 0x175);
ODERSO_OFFSET(HiveMapAvoider, space, 0x176);
ODERSO_OFFSET(HiveMapAvoider, stainedGlass, 0x177);
ODERSO_OFFSET(HiveMapAvoider, stairs, 0x178);
ODERSO_OFFSET(HiveMapAvoider, tomes, 0x179);
ODERSO_OFFSET(HiveMapAvoider, toxic, 0x17A);
ODERSO_OFFSET(HiveMapAvoider, triangles, 0x17B);
ODERSO_OFFSET(HiveMapAvoider, twisted, 0x17C);
ODERSO_OFFSET(HiveMapAvoider, underTheSea, 0x17D);
ODERSO_OFFSET(HiveMapAvoider, boardwalk, 0x17E);
ODERSO_OFFSET(HiveMapAvoider, office2, 0x17F);
ODERSO_OFFSET(HiveMapAvoider, chime, 0x180);
ODERSO_OFFSET(HiveMapAvoider, chinaTown, 0x181);
ODERSO_OFFSET(HiveMapAvoider, construction, 0x182);
ODERSO_OFFSET(HiveMapAvoider, facility2, 0x183);
ODERSO_OFFSET(HiveMapAvoider, goldrush, 0x184);
ODERSO_OFFSET(HiveMapAvoider, hacienda, 0x185);
ODERSO_OFFSET(HiveMapAvoider, harborstead, 0x186);
ODERSO_OFFSET(HiveMapAvoider, harvest2, 0x187);
ODERSO_OFFSET(HiveMapAvoider, hospital, 0x188);
ODERSO_OFFSET(HiveMapAvoider, humbugStreet, 0x189);
ODERSO_OFFSET(HiveMapAvoider, kingston, 0x18A);
ODERSO_OFFSET(HiveMapAvoider, madhouse, 0x18B);
ODERSO_OFFSET(HiveMapAvoider, nexusCity, 0x18C);
ODERSO_OFFSET(HiveMapAvoider, plasma, 0x18D);
ODERSO_OFFSET(HiveMapAvoider, pripyat, 0x18E);
ODERSO_OFFSET(HiveMapAvoider, sunsetTerrace, 0x18F);
ODERSO_OFFSET(HiveMapAvoider, spookavera, 0x190);
ODERSO_OFFSET(HiveMapAvoider, talavera, 0x191);
ODERSO_OFFSET(HiveMapAvoider, townSquare, 0x192);
ODERSO_OFFSET(HiveMapAvoider, tropica, 0x193);
ODERSO_OFFSET(HiveMapAvoider, tuscany, 0x194);
ODERSO_OFFSET(HiveMapAvoider, winterFair, 0x195);
ODERSO_OFFSET(HiveMapAvoider, warpPending, 0x196);
ODERSO_OFFSET(HiveMapAvoider, requeuePending, 0x197);
ODERSO_OFFSET(HiveMapAvoider, requeueTimer, 0x198);
ODERSO_OFFSET(HiveMapAvoider, requeueDelay, 0x19C);
ODERSO_OFFSET(HiveMapAvoider, game, 0x1A0);
ODERSO_OFFSET(HiveMapAvoider, teamsize, 0x1C0);
#endif
