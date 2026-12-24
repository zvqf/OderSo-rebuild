#pragma once
#include <memory>
#include "../sdk/Game.h"
#include "../core/HudModule.h"

// vtable 0x7b7150, constructor 0x38cef0
class BulletHell final : public HudModule {
public:
    struct Game {                                      // the mini-game (0xEE8 bytes, vtable 0x7bb0e0, constructor 0x41ad30): game, levels and enemies not translated
        virtual ~Game() = default;                 // 0 0x41b2e0
        virtual void vf1() {}                      // 1
        virtual void render(double seconds) { ODERSO_UNPORTED(0x506c80); }   // 2: advances then draws, in a frame of 640 x 480 screen pixels
        virtual void onAction(int action) { ODERSO_UNPORTED(0x509410); }     // 3
        virtual bool pausesAlone() { return false; }   // 4 0x63940
        void pause(bool on) { paused = on; selected = 0; }   // 0x506c30
        int selected = 0;                          // + 0x88, pause menu line
        bool paused = false;                       // + 0x92
    };
    float scale{};                                // 0xB0
    int shoot{};                                  // 0xB4
    int bomb{};                                   // 0xB8
    int focus{};                                  // 0xBC
    int left{};                                   // 0xC0
    int right{};                                  // 0xC4
    int up{};                                     // 0xC8
    int down{};                                   // 0xCC
    int pauseBack{};                              // 0xD0
    int select{};                                 // 0xD4
    sdk::Mesh square{};                           // 0xD8
    std::byte _unkE0[624]{};
    sdk::Mesh picture{};                          // 0x350
    std::byte _unk358[624]{};
    sdk::Mesh flippedPicture{};                   // 0x5C8
    std::byte _unk5D0[624]{};
    sdk::Mesh orbTopTile{};                       // 0x840
    std::byte _unk848[624]{};
    sdk::Mesh orbLowTile{};                       // 0xAB8
    std::byte _unkAC0[624]{};
    sdk::Mesh playerBack{};                       // 0xD30
    std::byte _unkD38[624]{};
    sdk::Mesh playerFront{};                      // 0xFA8
    std::byte _unkFB0[624]{};
    sdk::Mesh face{};                             // 0x1220
    std::byte _unk1228[624]{};
    std::shared_ptr<Game> game{};                 // 0x1498
    const void* textureBomb{};                    // 0x14A8
    const void* textureOrb{};                     // 0x14B0
    const void* textureSmallTileOrb{};            // 0x14B8
    const void* textureSmallOrb{};                // 0x14C0
    const void* textureTnt{};                     // 0x14C8
    const void* textureExperienceOrb{};           // 0x14D0
    const void* textureDispenser{};               // 0x14D8
    const void* textureFireball{};                // 0x14E0
    const void* textureDiamond{};                 // 0x14E8
    const void* textureArrow{};                   // 0x14F0
    const void* textureBee{};                     // 0x14F8
    const void* textureChicken{};                 // 0x1500
    const void* textureCreeper{};                 // 0x1508
    const void* textureSpider{};                  // 0x1510
    const void* textureSteve{};                   // 0x1518
    const void* textureAlex{};                    // 0x1520
    const void* textureHerobrine{};               // 0x1528

    BulletHell();
    std::string getName() override;  // 1 0x391960
    std::string getTranslationKey() override;  // 3 0x391ad0
    void onKeyEvent(int k, bool down, bool* cancel) override;  // 10 0x392050
    void onEnable() override;  // 11 0x391c60
    void onMouseEvent(int button, bool down, bool* cancel) override;  // 31 0x392110
    void onControllerEvent(int button, bool down, bool* cancel) override;  // 33 0x392240
    void initPosition() override;  // 39 0x392330
    void render() override;  // 40 0x392460
    void renderInEditor(bool selected) override;  // 41 0x399170
    Vec2 getSize() override;  // 42 0x399360
    void press(int k, bool pressed, bool* cancel);
    void buildMeshes();                           
    void loadTextures();                          
};
#if defined(_MSC_VER)
ODERSO_OFFSET(BulletHell, scale, 0xB0);
ODERSO_OFFSET(BulletHell, shoot, 0xB4);
ODERSO_OFFSET(BulletHell, bomb, 0xB8);
ODERSO_OFFSET(BulletHell, focus, 0xBC);
ODERSO_OFFSET(BulletHell, left, 0xC0);
ODERSO_OFFSET(BulletHell, right, 0xC4);
ODERSO_OFFSET(BulletHell, up, 0xC8);
ODERSO_OFFSET(BulletHell, down, 0xCC);
ODERSO_OFFSET(BulletHell, pauseBack, 0xD0);
ODERSO_OFFSET(BulletHell, select, 0xD4);
ODERSO_OFFSET(BulletHell, square, 0xD8);
ODERSO_OFFSET(BulletHell, picture, 0x350);
ODERSO_OFFSET(BulletHell, flippedPicture, 0x5C8);
ODERSO_OFFSET(BulletHell, orbTopTile, 0x840);
ODERSO_OFFSET(BulletHell, orbLowTile, 0xAB8);
ODERSO_OFFSET(BulletHell, playerBack, 0xD30);
ODERSO_OFFSET(BulletHell, playerFront, 0xFA8);
ODERSO_OFFSET(BulletHell, face, 0x1220);
ODERSO_OFFSET(BulletHell, game, 0x1498);
ODERSO_OFFSET(BulletHell, textureBomb, 0x14A8);
ODERSO_OFFSET(BulletHell, textureOrb, 0x14B0);
ODERSO_OFFSET(BulletHell, textureSmallTileOrb, 0x14B8);
ODERSO_OFFSET(BulletHell, textureSmallOrb, 0x14C0);
ODERSO_OFFSET(BulletHell, textureTnt, 0x14C8);
ODERSO_OFFSET(BulletHell, textureExperienceOrb, 0x14D0);
ODERSO_OFFSET(BulletHell, textureDispenser, 0x14D8);
ODERSO_OFFSET(BulletHell, textureFireball, 0x14E0);
ODERSO_OFFSET(BulletHell, textureDiamond, 0x14E8);
ODERSO_OFFSET(BulletHell, textureArrow, 0x14F0);
ODERSO_OFFSET(BulletHell, textureBee, 0x14F8);
ODERSO_OFFSET(BulletHell, textureChicken, 0x1500);
ODERSO_OFFSET(BulletHell, textureCreeper, 0x1508);
ODERSO_OFFSET(BulletHell, textureSpider, 0x1510);
ODERSO_OFFSET(BulletHell, textureSteve, 0x1518);
ODERSO_OFFSET(BulletHell, textureAlex, 0x1520);
ODERSO_OFFSET(BulletHell, textureHerobrine, 0x1528);
#endif
