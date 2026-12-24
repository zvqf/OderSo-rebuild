#pragma once
#include "../core/HudModule.h"

// vtable 0x7b8020, constructor 0x3cb420
class Compass final : public HudModule {
public:
    float size{};                                 // 0xB0
    Color color{};                                // 0xB4
    int range{};                                  // 0xC4
    bool showWaypoints{};                         // 0xC8

    Compass();
    std::string getName() override;  // 1 0x3ccc60
    std::string getTranslationKey() override;  // 3 0x3ccdb0
    std::vector<std::string> getAliases() override;  // 38 0x3cf470
    void initPosition() override;  // 39 0x3ccf50
    void render() override;  // 40 0x3cd020
    Vec2 getSize() override;  // 42 0x3cf420
};
#if defined(_MSC_VER)
ODERSO_OFFSET(Compass, size, 0xB0);
ODERSO_OFFSET(Compass, color, 0xB4);
ODERSO_OFFSET(Compass, range, 0xC4);
ODERSO_OFFSET(Compass, showWaypoints, 0xC8);
#endif
