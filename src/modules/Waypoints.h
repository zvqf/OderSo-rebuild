#pragma once
#include <map>
#include <string>
#include "../sdk/Game.h"
#include "../core/HudModule.h"

// vtable 0x7a6530, constructor 0x176c60
class Waypoints final : public Module {
public:
    struct Waypoint { Vec3 position; int dimension = 0; Color color; std::string world; };   // 0x48 bytes
    sdk::Mesh plate{};                            // 0x80
    std::byte _unk88[624]{};
    std::map<std::string, Waypoint> waypoints{};  // 0x2F8
    bool _3d{};                                   // 0x308
    bool interdimensional{};                      // 0x309
    bool showCoordinates{};                       // 0x30A
    std::byte _unk30B[1]{};
    float size{};                                 // 0x30C
    bool chatWaypoints{};                         // 0x310
    bool ignoreWorldCheck{};                      // 0x311

    Waypoints();
    std::string getName() override;  // 1 0x179770
    std::string getTranslationKey() override;  // 3 0x1798d0
    void onFrame() override;  // 13 0x179a60
    void onRenderLevel(void* ctx) override;  // 15 0x17bf80
    void loadConfig(const Json& json) override;  // 18 0x17e390
    void saveConfig(Json& json) override;  // 19 0x182f20
    bool add(const std::string& name, Vec3 position, int dimension, Color color, const std::string& world);// 0x187ed0
    bool shown(const Waypoint& w, int here, Vec3& at) const;
    static std::string title(const std::string& name, const Waypoint& w, int here, float distance);
    static std::string coordinates(Vec3 at);      
    static float fade(Vec3 d, float distance);    
};
#if defined(_MSC_VER)
ODERSO_OFFSET(Waypoints, plate, 0x80);
ODERSO_OFFSET(Waypoints, waypoints, 0x2F8);
ODERSO_OFFSET(Waypoints, _3d, 0x308);
ODERSO_OFFSET(Waypoints, interdimensional, 0x309);
ODERSO_OFFSET(Waypoints, showCoordinates, 0x30A);
ODERSO_OFFSET(Waypoints, size, 0x30C);
ODERSO_OFFSET(Waypoints, chatWaypoints, 0x310);
ODERSO_OFFSET(Waypoints, ignoreWorldCheck, 0x311);
#endif
