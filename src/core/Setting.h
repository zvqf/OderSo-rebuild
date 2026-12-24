#pragma once
#include "Types.h"

enum class SettingType : int { Float = 0, Double = 1, Int64 = 2, Int = 3, Color = 4, Bool = 5, String = 6, Enum = 7, Keybind = 8, Button = 9 };

// 0x70 bytes
struct EnumEntry {
    std::string name;                 // 0x00
    std::uint8_t value = 0;           // 0x20
    std::function<bool()> isAvailable = [] { return true; }; // 0x28 (default set by 0x38acf4)
    EnumEntry(std::string n, std::uint8_t v) : name(std::move(n)), value(v) {}
    std::byte _pad68[8]{};
};

// 0x20 bytes
struct EnumSetting {
    std::vector<EnumEntry> entries;   // 0x00
    int selected = 0;                 // 0x18
    EnumSetting& add(const char* name, std::uint8_t value) { entries.emplace_back(name, value); return *this; }
    const EnumEntry& current() const { return entries.at(selected); }
};

// Index 8: never seen in the DLL, unknown type.
using SettingValue = std::variant<std::monostate, float, double, std::int64_t, int, Color, bool, std::string, void*, std::function<void()>>;

// 0x178 bytes
struct Setting {
    std::string name;                 // 0x00
    std::string description;          // 0x20
    SettingType type{};               // 0x40
    void* value = nullptr;            // 0x48 (enumeration: &selected)
    SettingValue defaultValue;        // 0x50 (button: the action)
    SettingValue min;                 // 0x98 (button: the label)
    SettingValue max;                 // 0xE0
    union {                           // 0x128
        EnumSetting* options = nullptr;   // enumeration
        bool noMaximum;                   // integer: only min is applied
    };
    std::function<bool()> shownWhen;  // 0x130: display condition in the menu (empty = always)
    bool isNew = false;               // 0x170: "NEW" badge
    bool dragging = false;            // 0x171: slider held with the mouse

    void reset();                     // part of 0x26dff0
    void clamp();                     // 0x26f760
};

#if defined(_MSC_VER) && defined(_WIN64) && (!defined(_ITERATOR_DEBUG_LEVEL) || _ITERATOR_DEBUG_LEVEL == 0)
static_assert(sizeof(EnumEntry) == 0x70);
static_assert(sizeof(EnumSetting) == 0x20);
static_assert(sizeof(Setting) == 0x178);
ODERSO_OFFSET(Setting, type, 0x40);
ODERSO_OFFSET(Setting, value, 0x48);
ODERSO_OFFSET(Setting, defaultValue, 0x50);
ODERSO_OFFSET(Setting, min, 0x98);
ODERSO_OFFSET(Setting, max, 0xE0);
ODERSO_OFFSET(Setting, shownWhen, 0x130);
ODERSO_OFFSET(Setting, isNew, 0x170);
ODERSO_OFFSET(Setting, dragging, 0x171);
#endif
