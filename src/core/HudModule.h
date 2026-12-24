#pragma once
#include "Module.h"
namespace sdk { struct UIControl; }
Color rainbow();                                   // hue over 3 seconds, repeated everywhere in the DLL
void fadeColor(Color& current, const Color& pressed, const Color& released, bool down, bool animate, float speed);   // 0x3d5320, 0x376d00

enum class Anchor : int { TopLeft, TopRight, BottomLeft, BottomRight };

class HudModule : public Module {                  // vtable 0x7a6990, 45 entries
public:
    float x = -1;                                  // 0x80 (relative to the anchor)
    float y = -1;                                  // 0x84
    bool centeredHorizontally = false;             // 0x88
    bool centeredVertically = false;               // 0x89
    EnumSetting anchor;                            // 0x90

    HudModule(int key, Category category, const std::string& description);
    bool isHudModule() override;                   // 29
    bool vf35() override;                          // 35
    void resetSettings() override;                 // 37 0x1b4430
    void loadConfig(const Json& json) override;    // 18 0x1b28e0
    void saveConfig(Json& json) override;           // 19 0x1b3540
    virtual void initPosition();                   // 39
    virtual void render();                         // 40 (empty)
    virtual void renderInEditor(bool selected);    // 41 0x1b28b0
    virtual Vec2 getSize();                        // 42 0x155950
    virtual bool isHovered(float mx, float my);    // 43 0x1b27d0
    virtual bool shouldRender();                   // 44 0x1b25e0

    Vec2 getPosition(float px, float py);          // 0x1b2360
protected:
    void drawEditorOverlay();                      // 0x1a5460
    void drawEditorLabel(const std::string& label, Vec2 elementSize, bool selected);
    static Vec2 labelSize(const std::string& label, Vec2 elementSize);
    struct VanillaElement {
        bool &found, &moved, &wasMoving;
        sdk::UIControl*& control;
        Vec2 &original, &size, &lastPosition;
        std::function<void()> onFound{};
        bool recheck = false;                      // checks that the control still exists
        void release();
        bool acquire(const char* name);            // false: nothing to do this frame
    };
    void followVanilla(VanillaElement e, bool move);
};

class TextHudModule : public HudModule {           // vtable 0x7a9d00, 46 entries
public:
    EnumSetting font;                              // 0xB0
    bool shadow = true;                            // 0xD0
    bool rainbowText = false;                      // 0xD1
    Color textColor;                               // 0xD4
    float _unkE4 = 0;                              // 0xE4
    EnumSetting modTextType;                       // 0xE8
    bool background = false;                       // 0x108
    Color backgroundColor;                         // 0x10C
    bool outline = false;                          // 0x11C
    float outlineSize = 1;                         // 0x120
    Color outlineColor;                            // 0x124
    bool roundCorners = true;                      // 0x134
    float roundness = 10;                          // 0x138
    float radius = 4.2f;                           // 0x13C
    float size = 1;                                // 0x140
    bool brackets = true;                          // 0x144

    enum TextType { None, Prefix, Suffix };

    TextHudModule(int key, Category category, const std::string& description);
    void render() override;                        // 40 0x21c350
    Vec2 getSize() override;                       // 42 0x1ad630
    virtual std::string getText();                 // 45 0x155930

protected:
    int fontId() const { return font.selected == 1 ? 6 : 7; }
    void removeSuffix();                           // inlined in the constructors concerned
    void drawBackground();                         // 0x1ac920
    std::string bracketed(std::string s) const { return brackets ? "[" + s + "]" : s; }
};
#if defined(_MSC_VER)
ODERSO_OFFSET(HudModule, centeredHorizontally, 0x88);
ODERSO_OFFSET(HudModule, centeredVertically, 0x89);
ODERSO_OFFSET(HudModule, anchor, 0x90);
ODERSO_OFFSET(TextHudModule, font, 0xB0);
ODERSO_OFFSET(TextHudModule, shadow, 0xD0);
ODERSO_OFFSET(TextHudModule, rainbowText, 0xD1);
ODERSO_OFFSET(TextHudModule, textColor, 0xD4);
ODERSO_OFFSET(TextHudModule, modTextType, 0xE8);
ODERSO_OFFSET(TextHudModule, background, 0x108);
ODERSO_OFFSET(TextHudModule, backgroundColor, 0x10C);
ODERSO_OFFSET(TextHudModule, outline, 0x11C);
ODERSO_OFFSET(TextHudModule, outlineSize, 0x120);
ODERSO_OFFSET(TextHudModule, outlineColor, 0x124);
ODERSO_OFFSET(TextHudModule, roundCorners, 0x134);
ODERSO_OFFSET(TextHudModule, roundness, 0x138);
ODERSO_OFFSET(TextHudModule, radius, 0x13C);
ODERSO_OFFSET(TextHudModule, size, 0x140);
ODERSO_OFFSET(TextHudModule, brackets, 0x144);
#endif
