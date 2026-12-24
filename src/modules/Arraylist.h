#pragma once
#include <vector>
#include "../core/HudModule.h"

// vtable 0x7bd0c0, constructor 0x4b9940
class Arraylist final : public Module {
public:
    struct Row { Module* module; std::string name; float width; };
    float listWidth = 10;                         // 0x80
    bool clicktoggle{};                           // 0x84
    bool background{};                            // 0x85
    bool keybinds{};                              // 0x86
    std::byte _unk87[1]{};
    float opacity{};                              // 0x88
    float colorSpeed{};                           // 0x8C
    float saturation{};                           // 0x90
    Color color{};                                // 0x94
    float listHeight{};                           // 0xA4

    Arraylist();
    std::string getName() override;  // 1 0x4bc3f0
    std::string getTranslationKey() override;  // 3 0x4bc550
    void onRender14(void* ctx) override;  // 14 0x4bc6e0
    static std::vector<Arraylist::Row> rows();    
    Color textColor(int row) const;               
};
#if defined(_MSC_VER)
ODERSO_OFFSET(Arraylist, listWidth, 0x80);
ODERSO_OFFSET(Arraylist, clicktoggle, 0x84);
ODERSO_OFFSET(Arraylist, background, 0x85);
ODERSO_OFFSET(Arraylist, keybinds, 0x86);
ODERSO_OFFSET(Arraylist, opacity, 0x88);
ODERSO_OFFSET(Arraylist, colorSpeed, 0x8C);
ODERSO_OFFSET(Arraylist, saturation, 0x90);
ODERSO_OFFSET(Arraylist, color, 0x94);
ODERSO_OFFSET(Arraylist, listHeight, 0xA4);
#endif
