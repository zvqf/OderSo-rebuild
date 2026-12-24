#pragma once
#include "../core/HudModule.h"

// vtable 0x7a9800, constructor 0x210740
class Subtitles final : public Module {
public:
    struct Place { Vec3 position; bool everywhere = false; std::int64_t time = 0; };   // 0x18 bytes
    struct Sound {                                 // 0x88 bytes
        std::byte lock[0x50]{};                    // std::mutex in the DLL
        std::vector<Place> places;                 // 0x50
        std::string text;                          // 0x68
        const Place* nearest(Vec3 to) const;       // 0x34f70
        bool audible(Vec3 from) const;             // 0x353a0, 20 blocks
    };
    struct Caption { std::string text; Sound sound; };   // 0xA8 bytes
    float size{};                                 // 0x80
    Color textColor{};                            // 0x84
    Color backgroundColor{};                      // 0x94
    std::byte _unkA4[4]{};
    EnumSetting font{};                           // 0xA8
    std::vector<Caption> captions{};              // 0xC8
    std::vector<Sound> shown{};                   // 0xE0

    Subtitles();
    std::string getName() override;  // 1 0x212b90
    std::string getTranslationKey() override;  // 3 0x212cf0
    void onRender14(void* ctx) override;  // 14 0x212e80
    void onReceivePacket(void* packet, bool* cancel) override;  // 23 0x214830
    void add(const std::string& text, Vec3 position, bool everywhere);// 0x2124d0
};
#if defined(_MSC_VER)
ODERSO_OFFSET(Subtitles, size, 0x80);
ODERSO_OFFSET(Subtitles, textColor, 0x84);
ODERSO_OFFSET(Subtitles, backgroundColor, 0x94);
ODERSO_OFFSET(Subtitles, font, 0xA8);
ODERSO_OFFSET(Subtitles, captions, 0xC8);
ODERSO_OFFSET(Subtitles, shown, 0xE0);
#endif
