#pragma once
#include <deque>
#include <string>
#include <vector>
#include "Setting.h"
class ClickGui;
class HudModule;
class Module;
namespace sdk { namespace draw { struct Rect; } }

// Window of the ClickGui module (0x473330): module grid, configurations, settings, HUD editor, palette, crosshair editor.
// All the state is that of the DLL's globals 0x977b04 and following.
class Menu {
    friend struct MenuProbe;                      // tests
public:
    enum Tab : std::uint8_t { Modules, Configs, ModuleSettings, ClientSettings, HudEditor, ColorPicker, CrosshairEditor };
    static Menu& instance();

    void draw();                                   // 0x473330, every frame while ClickGui is enabled
    void key(int key, bool down, bool& cancel);    // 0x47c7f0
    void button(int button, bool down);            // 0x54c2e0: 1 left, 2 right, 3 middle
    void wheel(bool up);                           // 0x47e0a0
    void moved();                                  // the mouse moved (position in sdk::backend())
    void show(Tab next);                           // 0x45f540
    void openCrosshairEditor();                    // 0x41cf30

    Tab tab = Modules, previous = Modules;         // 0x977b04, 0x977b17
    Module* selected = nullptr;                    // 0x977a68
    int settingScroll = 0, pendingWheel = 0;       // 0x977a98, 0x977770
    float gridScroll = 0, tooltipWidth = 0;        // 0x977adc
    bool listReady = false;                        // 0x977a70
    bool searching = false; std::string search;    // 0x9777b0, 0x972cb8
    Setting* openList = nullptr; float listTop = -1;   // 0x977a88, 0x972d90: open drop-down menu
    bool waitingKey = false; Setting* keySetting = nullptr;   // 0x977aa8, 0x9777b8
    Color* edited = nullptr; Color savedColor{};   // 0x977aa0, 0x972e10
    HudModule* chosen = nullptr;                   // 0x977c30, in the HUD editor
    std::string tooltip;                           // 0x972c98

private:
    using Rect = sdk::draw::Rect;
    struct Paint { Color fill, hover, line; };
    struct Switch { Color normal, hover; };
    bool held[3]{}, clicked[3]{};                  // 0x975774, 0x975777: left, right, middle
    Vec2 mouse{};                                  // 0x9777a8
    float winX = 0, winY = 0, winW = 0, winH = 0, secX = 0, secY = 0, secW = 0, secH = 0;
    Paint accent, card, config, panel, plain;      // 0x972df0..., 0x47b870
    Switch on, off, blocked;
    ClickGui* gui = nullptr;
    std::vector<Module*> list;                     // 0x9777c0
    bool caret = true; std::int64_t caretTime = 0;   // 0x972e20, 0x977ac0
    bool barDrag = false; float barY = -1;         // 0x977ae0, 0x972e34
    bool dragSquare = false, dragHue = false, dragAlpha = false;   // 0x977b14
    bool gridSquare = false, gridHue = false, gridAlpha = false;   // 0x977b34, crosshair editor
    bool moving = false; HudModule* moved_ = nullptr; Vec2 grab{};   // 0x977c24
    bool leaveEditor = false, middleX = false, middleY = false;   // 0x977c64
    std::int64_t arrowDown[4]{}, arrowRepeat[4]{};   // 0x977c68, 0x977c88

    bool over(const Rect& r) const;
    bool take(int button = 0);                     // click not used yet
    void colors();                                 // 0x47b870
    void outline(const Rect& r, const Color& fill, const Color& line, float radius, int parts = 15);
    bool textButton(const Rect& r, const std::string& label, bool scaled = false, float dim = 1);
    void tabButton(int index, const std::string& label);   // 0x46bf50
    void folderButton();
    void sort();                                   // 0x47db90
    void layout();
    void grid();
    void searchBar();                              // 0x4678b0
    void scrollbar(float max);                     // 0x4687c0
    void moduleCard(Module& m, Rect r);            // 0x45c490
    void settings(const std::vector<Setting*>& all, const std::string& title);   // 0x45fba0
    void settingRow(Setting& s, float y, float x);
    void number(Setting& s, float y, float x);
    void label(const Setting& s, const std::string& text, float x, float y, float room);
    void dropDown();
    void configs();                                // 0x468a60
    void colorPicker();                            // 0x46c380
    void crosshairEditor();                        // 0x46ea30
    void hudEditor();                              // 0x47be80
    void moveChosen(int key);                      // 0x480ad0
    void place(HudModule& m, Vec2 at);
    void backdrop();
    void showTooltip();                            // 0x45c190
    void close();
    int bindConflict(int code);                    // 0: aucun
    Vec2 cell{};                                  // size of a card
    float gridExtra = -1;                         // possible scrolling, -1 if everything fits
};
