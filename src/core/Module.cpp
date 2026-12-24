#include "Module.h"
#include <algorithm>
#include "../sdk/Game.h"

void Setting::reset() {
    switch (type) {
        case SettingType::Float: *static_cast<float*>(value) = std::get<float>(defaultValue); break;
        case SettingType::Double: *static_cast<double*>(value) = std::get<double>(defaultValue); break;
        case SettingType::Int64: *static_cast<std::int64_t*>(value) = std::get<std::int64_t>(defaultValue); break;
        case SettingType::Int:
        case SettingType::Enum:
        case SettingType::Keybind: *static_cast<int*>(value) = std::get<int>(defaultValue); break;
        case SettingType::Color: *static_cast<Color*>(value) = std::get<Color>(defaultValue); break;
        case SettingType::Bool: *static_cast<bool*>(value) = std::get<bool>(defaultValue); break;
        case SettingType::String: *static_cast<std::string*>(value) = std::get<std::string>(defaultValue); break;
        case SettingType::Button: break;
    }
}

void Setting::clamp() {
    // comparison order is the DLL's (the minimum wins if min > max)
    auto apply = [this](auto* v) {
        using T = std::remove_pointer_t<decltype(v)>;
        const T hi = std::get<T>(max), lo = std::get<T>(min);
        if (hi <= *v) *v = hi;
        if (*v <= lo) *v = lo;
    };
    switch (type) {
        case SettingType::Float: apply(static_cast<float*>(value)); break;
        case SettingType::Double: apply(static_cast<double*>(value)); break;
        case SettingType::Int64: apply(static_cast<std::int64_t*>(value)); break;
        case SettingType::Int:
            if (noMaximum) *static_cast<int*>(value) = std::max(*static_cast<int*>(value), std::get<int>(min));
            else apply(static_cast<int*>(value));
            break;
        case SettingType::Color: {
            auto unit = [](float& v) { v = v >= 1.0f ? 1.0f : v <= 0.0f ? 0.0f : v; };
            Color& c = *static_cast<Color*>(value);
            unit(c.r); unit(c.g); unit(c.b);
            if (c.a != -1.0f) unit(c.a);                     // -1 = color without transparency
            break;
        }
        case SettingType::Enum: {
            int& v = *static_cast<int*>(value);
            v = std::max(0, std::min(v, static_cast<int>(options->entries.size()) - 1));
            break;
        }
        default: break;
    }
}

Module::Module(int k, Category c, const std::string& desc) : key(k), category(c), description(desc) {
    addBool(XS("enabled"), XS(""), &enabled, false);
    addBool(XS("favorite"), XS(""), &favorite, false);
    addKeybind(XS("Key"), XS("The key to enable this module with"), &key, k);
    addBool(XS("Visible"), XS("Changes the visibility of the module in the Arraylist"), &visible, true);
    addButton(XS("Reset settings"), XS("Resets the settings of this module to their respective default values"), [this] { resetSettings(); }, XS("Reset"));
}
Module::~Module() { for (Setting* s : settings) delete s; }

std::string Module::getDisplayName() { return getName(); }
std::string Module::getTranslationKey() { return XS("mod.module.name"); }
int Module::getKey() { return key; }
void Module::setKey(int value) { key = value; }
bool Module::vf06() { return true; }
void Module::vf07() {}
void Module::onTick() {}
void Module::onKeyEvent(int, bool, bool*) {}
void Module::onEnable() {}
void Module::onDisable() {}
void Module::onFrame() {}
void Module::onRender14(void*) {}
void Module::onRenderLevel(void*) {}
void Module::vf16(void*) {}
void Module::vf17(void*) {}

static std::string configKey(const Setting& s) { return s.name == XS("Key") ? std::string(XS("keybind")) : s.name; }

void loadSettings(const std::vector<Setting*>& settings, const Json& saved) {
    for (Setting* s : settings) {
        const std::string k = configKey(*s);
        if (!saved.contains(k)) { s->reset(); s->clamp(); continue; }
        const Json v = saved.at(k);
        if (v.isNull()) continue;
        switch (s->type) {
            case SettingType::Float: *static_cast<float*>(s->value) = v.number<float>(); break;
            case SettingType::Double: *static_cast<double*>(s->value) = v.number<double>(); break;
            case SettingType::Int64: *static_cast<std::int64_t*>(s->value) = v.number<std::int64_t>(); break;
            case SettingType::Int:
            case SettingType::Enum:
            case SettingType::Keybind: *static_cast<int*>(s->value) = v.number<int>(); break;
            case SettingType::Color: {
                Color& c = *static_cast<Color*>(s->value);
                c.r = v.at(XS("red")).number<float>();
                c.g = v.at(XS("green")).number<float>();
                c.b = v.at(XS("blue")).number<float>();
                if (std::get<Color>(s->defaultValue).a != -1.0f) c.a = v.at(XS("alpha")).number<float>();
                break;
            }
            case SettingType::Bool: *static_cast<bool*>(s->value) = v.boolean(); break;
            case SettingType::String: *static_cast<std::string*>(s->value) = v.string(); break;
            case SettingType::Button: break;
        }
        s->clamp();
    }
}
Json saveSettings(const std::vector<Setting*>& settings) {
    Json out;
    for (Setting* s : settings) {
        const std::string k = configKey(*s);
        switch (s->type) {
            case SettingType::Float: out[k] = *static_cast<float*>(s->value); break;
            case SettingType::Double: out[k] = *static_cast<double*>(s->value); break;
            case SettingType::Int64: out[k] = *static_cast<std::int64_t*>(s->value); break;
            case SettingType::Int:
            case SettingType::Enum:
            case SettingType::Keybind: out[k] = *static_cast<int*>(s->value); break;
            case SettingType::Color: {
                const Color& c = *static_cast<Color*>(s->value);
                Json j;
                j[XS("red")] = c.r; j[XS("green")] = c.g; j[XS("blue")] = c.b;
                if (std::get<Color>(s->defaultValue).a != -1.0f) j[XS("alpha")] = c.a;
                out[k] = j;
                break;
            }
            case SettingType::Bool: out[k] = *static_cast<bool*>(s->value); break;
            case SettingType::String: out[k] = *static_cast<std::string*>(s->value); break;
            case SettingType::Button: break;
        }
    }
    return out;
}

void Module::loadConfig(const Json& json) {
    const std::string name = getDisplayName();
    if (json.contains(name) && !json.at(name).isNull()) {
        const Json saved = json.at(name);
        const bool wasEnabled = enabled;
        loadSettings(settings, saved);
        if (isBlockedHere()) enabled = false;
        if (enabled != wasEnabled) { if (enabled) onEnable(); else onDisable(); }
    } else {
        for (Setting* s : settings) { s->reset(); s->clamp(); }
    }
    if (!vf06() && enabled) disable();                       // module that cannot stay enabled from one session to the next
}

void Module::saveConfig(Json& json) {
    const std::string name = getDisplayName();
    json.erase(name);
    json[name] = saveSettings(settings);
}
bool Module::isHold() { return false; }
bool Module::isVisible() { return visible; }
void Module::onSendPacket(void*, bool*) {}
void Module::onReceivePacket(void*, bool*) {}
bool Module::vf24() { return false; }
void Module::vf25(void*) {}
void Module::onTooltip(void*, void*) {}
bool Module::vf27() { return false; }
void Module::onScroll(bool, bool*) {}
bool Module::isHudModule() { return false; }
void Module::onMouseEvent(int, bool, bool*) {}
void Module::onControllerEvent(int, bool, bool*) {}
void Module::onAttack(void*) {}
bool Module::vf35() { return true; }
void Module::vf36() {}
std::vector<std::string> Module::getAliases() { return {}; }

// A module limited to some servers, or listed in blocked.json, is refused.
bool Module::isBlockedHere() {
    if (sdk::getLocalPlayer() && !onlyOnServers.empty()) {
        const std::string server = sdk::getServerName();
        if (!server.empty())
            for (const std::string& s : onlyOnServers)
                if (server.find(s) != std::string::npos) return true;
    }
    return sdk::isModuleBlocked(getDisplayName()) || sdk::isModuleBlocked(getTranslationKey());
}

void Module::applyState(bool down) {
    bool next = down;
    if (isHold()) {
        if (enabled == down) return;
    } else {
        if (!down) return;
        next = !enabled;
    }
    setState(next);
}

void Module::setState(bool next) {
    enabled = next;
    notifyToggle();
    if (isBlockedHere()) {
        if (next) {
            enabled = false;
            sdk::displayBlockedMessage(getDisplayName());   // 0x271980
            return;
        }
    }
    sdk::notifyToggled(this, next);                          // 0x271d00
    if (next) onEnable(); else onDisable();
}

void Module::disable() {
    enabled = false;
    notifyToggle();
    sdk::notifyToggled(this, false);
    onDisable();
}

void Module::onKey(int k, bool down) {
    if (k == getKey()) applyState(down);
}

// Mouse: 1..3 -> 0..2, 4 = wheel (ignored), 5+ -> 3+. Mouse keys are stored as negative values.
int Module::translateMouseButton(int button) {
    if (button < 1 || button == 4) return -1;
    return button < 4 ? button - 1 : button - 2;
}
void Module::onMouseButton(int button, bool down) {
    if (getKey() > 0) return;
    if (translateMouseButton(button) == getKey() + 100) applyState(down);
}
void Module::onControllerButton(int button, bool down) {
    if (getKey() > 0) return;
    if (button == getKey() + 50) applyState(down);
}

void Module::notifyToggle() {
    if (isHold()) return;
    const std::string name = getDisplayName();
    sdk::log(name + " " + (enabled ? XS("Enabled") : XS("Disabled")));
}

// "enabled", "visible"/"Visible" and "Key" are not reset.
void Module::resetSettings() {
    for (Setting* s : settings) {
        if (s->name == XS("enabled") || s->name == XS("visible") || s->name == XS("Key") || s->name == XS("Visible")) continue;
        s->reset();
    }
}

Setting* Module::push(Setting* s) { settings.push_back(s); return s; }

template <class T>
static Setting* make(SettingType type, const char* name, const char* desc, void* value, T def, std::function<bool()> shownWhen, bool isNew) {
    auto* s = new Setting;
    s->name = name; s->description = desc; s->type = type; s->value = value;
    s->defaultValue = std::move(def); s->shownWhen = std::move(shownWhen); s->isNew = isNew;
    return s;
}
using Shown = std::function<bool()>;
Setting* Module::addBool(const char* n, const char* d, bool* v, bool def, Shown w, bool h) { *v = def; return push(make(SettingType::Bool, n, d, v, def, std::move(w), h)); }
Setting* Module::addFloat(const char* n, const char* d, float* v, float def, float lo, float hi, Shown w, bool h) {
    *v = def; auto* s = make(SettingType::Float, n, d, v, def, std::move(w), h); s->min = lo; s->max = hi; return push(s);
}
Setting* Module::addInt(const char* n, const char* d, int* v, int def, int lo, int hi, Shown w, bool h) {
    *v = def; auto* s = make(SettingType::Int, n, d, v, def, std::move(w), h); s->min = lo; s->max = hi; return push(s);
}
Setting* Module::addIntNoMax(const char* n, const char* d, int* v, int def, int lo, int hi, Shown w, bool h) { Setting* s = addInt(n, d, v, def, lo, hi, std::move(w), h); s->noMaximum = true; return s; }
Setting* Module::addColor(const char* n, const char* d, Color* v, Color def, Shown w, bool h) { *v = def; return push(make(SettingType::Color, n, d, v, def, std::move(w), h)); }
Setting* Module::addEnum(const char* n, const char* d, EnumSetting* v, int def, Shown w, bool h) { v->selected = def; auto* s = make(SettingType::Enum, n, d, &v->selected, def, std::move(w), h); s->options = v; return push(s); }
Setting* Module::addKeybind(const char* n, const char* d, int* v, int def, Shown w, bool h) { *v = def; return push(make(SettingType::Keybind, n, d, v, def, std::move(w), h)); }
Setting* Module::addString(const char* n, const char* d, std::string* v, std::string def, Shown w, bool h) { *v = def; return push(make(SettingType::String, n, d, v, std::move(def), std::move(w), h)); }
Setting* Module::addButton(const char* n, const char* d, std::function<void()> onClick, const char* label, Shown w, bool h) {
    auto* s = make(SettingType::Button, n, d, nullptr, std::move(onClick), std::move(w), h); s->min = std::string(label); return push(s);
}
void Module::removeSetting(const std::string& name) {
    std::erase_if(settings, [&](Setting* s) { if (s->name != name) return false; delete s; return true; });
}
