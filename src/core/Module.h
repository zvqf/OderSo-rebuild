#pragma once
#include <memory>
#include "Json.h"
#include "Setting.h"
#include "XorStr.h"

// Reads and writes a list of settings in a configuration.
void loadSettings(const std::vector<Setting*>& settings, const Json& saved);
Json saveSettings(const std::vector<Setting*>& settings);

// Names given from the menu/behavior; the order (= the vtable) is the DLL's.
enum class Category : int { Category0, Category1, Category2, Category3, Category4 };

class Module {                                     // vtable 0x7add10, 39 entries
public:
    int key;                                       // 0x08
    std::byte _pad0C[4]{};
    float listPosition = 0, listTarget = 0;        // 0x10, sliding in the Arraylist
    bool visible = true;                           // 0x18
    bool favorite = false;                         // 0x19
    Category category;                             // 0x1C
    std::string description;                       // 0x20
    bool enabled = false;                          // 0x40
    std::vector<Setting*> settings;                // 0x48
    std::byte _unk60[8]{};                         // 0x60
    std::vector<std::string> onlyOnServers;        // 0x68

    Module(int key, Category category, const std::string& description);   // 0x2431d0

    virtual ~Module();                                                    // 0
    virtual std::string getName() = 0;                                    // 1
    virtual std::string getDisplayName();                                 // 2  0x26eb90
    virtual std::string getTranslationKey();                              // 3  0x26eba0
    virtual int getKey();                                                 // 4  0x26ed40
    virtual void setKey(int value);                                       // 5  0x26ed50
    virtual bool vf06();                                                  // 6
    virtual void vf07();                                                  // 7
    virtual void onTick();                                                // 8
    virtual void onKey(int key, bool down);                               // 9  0x26ed60
    virtual void onKeyEvent(int key, bool down, bool* cancel);            // 10
    virtual void onEnable();                                              // 11
    virtual void onDisable();                                             // 12
    virtual void onFrame();                                               // 13
    virtual void onRender14(void* ctx);                                   // 14
    virtual void onRenderLevel(void* ctx);                                // 15
    virtual void vf16(void* ctx);                                         // 16
    virtual void vf17(void* ctx);                                         // 17
    virtual void loadConfig(const Json& json);                            // 18 0x258d00
    virtual void saveConfig(Json& json);                                  // 19 0x25c0e0
    virtual bool isHold();                                                // 20
    virtual bool isVisible();                                             // 21 0x99370
    virtual void onSendPacket(void* packet, bool* cancel);                // 22
    virtual void onReceivePacket(void* packet, bool* cancel);             // 23
    virtual bool vf24();                                                  // 24
    virtual void vf25(void* a);                                           // 25
    virtual void onTooltip(void* a, void* b);                             // 26
    virtual bool vf27();                                                  // 27
    virtual void onScroll(bool down, bool* cancel);                       // 28
    virtual bool isHudModule();                                           // 29
    virtual void onMouseButton(int button, bool down);                    // 30 0x26ff50
    virtual void onMouseEvent(int button, bool down, bool* cancel);       // 31
    virtual void onControllerButton(int button, bool down);               // 32 0x270890
    virtual void onControllerEvent(int button, bool down, bool* cancel);  // 33
    virtual void onAttack(void* target);                                  // 34
    virtual bool vf35();                                                  // 35
    virtual void vf36();                                                  // 36
    virtual void resetSettings();                                         // 37 0x26dff0
    virtual std::vector<std::string> getAliases();                        // 38 0x2729c0

    Setting* addBool(const char* name, const char* desc, bool* value, bool def, std::function<bool()> shownWhen = {}, bool isNew = false);
    Setting* addFloat(const char* name, const char* desc, float* value, float def, float min, float max, std::function<bool()> shownWhen = {}, bool isNew = false);
    Setting* addInt(const char* name, const char* desc, int* value, int def, int min, int max, std::function<bool()> shownWhen = {}, bool isNew = false);
    Setting* addColor(const char* name, const char* desc, Color* value, Color def, std::function<bool()> shownWhen = {}, bool isNew = false);
    Setting* addEnum(const char* name, const char* desc, EnumSetting* value, int def, std::function<bool()> shownWhen = {}, bool isNew = false);
    Setting* addKeybind(const char* name, const char* desc, int* value, int def, std::function<bool()> shownWhen = {}, bool isNew = false);
    Setting* addButton(const char* name, const char* desc, std::function<void()> onClick, const char* label, std::function<bool()> shownWhen = {}, bool isNew = false);
    Setting* addString(const char* name, const char* desc, std::string* value, std::string def, std::function<bool()> shownWhen = {}, bool isNew = false);
    Setting* addIntNoMax(const char* name, const char* desc, int* value, int def, int min, int max, std::function<bool()> shownWhen = {}, bool isNew = false);
    void removeSetting(const std::string& name);                          // 0x26e9e0
    void setState(bool next);             // with a notification, except on a server where the module is refused
    void disable();                       // without toggling, repeated in about fifteen methods
    bool isBlockedHere();                 // logic repeated in 0x26ed60, 0x26ff50, 0x270890, 0x18ff90

protected:
    void applyState(bool down);           // same
    void notifyToggle();                  // 0x2711b0
    static int translateMouseButton(int button);
private:
    Setting* push(Setting* s);
};

#if defined(_MSC_VER)
ODERSO_OFFSET(Module, key, 0x08);
ODERSO_OFFSET(Module, visible, 0x18);
ODERSO_OFFSET(Module, favorite, 0x19);
ODERSO_OFFSET(Module, category, 0x1C);
ODERSO_OFFSET(Module, description, 0x20);
ODERSO_OFFSET(Module, enabled, 0x40);
ODERSO_OFFSET(Module, settings, 0x48);
ODERSO_OFFSET(Module, onlyOnServers, 0x68);
static_assert(sizeof(Module) == 0x80);
#endif
