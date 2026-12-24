#pragma once
#include <string>
#include "../sdk/Game.h"
#include "../core/HudModule.h"

// vtable 0x7a9190, constructor 0x1f49f0
class SkinStealer final : public Module {
public:
    int stealKey{};                               // 0x80
    int cloneKey{};                               // 0x84
    bool selfSteal{};                             // 0x88
    bool skin{};                                  // 0x89
    bool cape{};                                  // 0x8A
    bool geometry{};                              // 0x8B
    bool copyPath{};                              // 0x8C
    bool clone{};                                 // 0x8D
    bool ignoreResourcePatch{};                   // 0x8E
    std::byte _unk8F[1]{};
    bool stealEntityTexture{};                    // 0x90
    bool stealHeld{};                             // 0x91
    bool cloneHeld{};                             // 0x92

    SkinStealer();
    std::string getName() override;  // 1 0x1f8360
    std::string getTranslationKey() override;  // 3 0x1f84c0
    void onTick() override;  // 8 0x1f8650
    static std::string toPng(const sdk::Image& image);// 0x200d90, uncompressed PNG
    static std::string freeSuffix(const std::function<bool(const std::string& suffix)>& taken);// "", " (2)", " (3)"...
    bool stealTextures(const sdk::SkinTarget& from);
    bool stealSkin(const sdk::SkinTarget& from);  
};
#if defined(_MSC_VER)
ODERSO_OFFSET(SkinStealer, stealKey, 0x80);
ODERSO_OFFSET(SkinStealer, cloneKey, 0x84);
ODERSO_OFFSET(SkinStealer, selfSteal, 0x88);
ODERSO_OFFSET(SkinStealer, skin, 0x89);
ODERSO_OFFSET(SkinStealer, cape, 0x8A);
ODERSO_OFFSET(SkinStealer, geometry, 0x8B);
ODERSO_OFFSET(SkinStealer, copyPath, 0x8C);
ODERSO_OFFSET(SkinStealer, clone, 0x8D);
ODERSO_OFFSET(SkinStealer, ignoreResourcePatch, 0x8E);
ODERSO_OFFSET(SkinStealer, stealEntityTexture, 0x90);
ODERSO_OFFSET(SkinStealer, stealHeld, 0x91);
ODERSO_OFFSET(SkinStealer, cloneHeld, 0x92);
#endif
