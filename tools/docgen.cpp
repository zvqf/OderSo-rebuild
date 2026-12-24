// Writes the module, command and setting reference from the code itself, so it cannot drift away from it.
#include <algorithm>
#include <cstdio>
#include <format>
#include <fstream>
#include <map>
#include <set>
#include <string>
#include "commands/CommandManager.h"
#include "core/GlobalSettings.h"
#include "core/ModuleManager.h"
#include "sdk/Game.h"
static std::string cell(std::string s) {
    std::string o; for (const char c : s) { if (c == '|') o += "\\|"; else if (c == '<') o += "&lt;"; else if (c == '\n') o += ' '; else o += c; }
    return o;
}
static const char* typeName(SettingType t) { static const char* n[] = {"number", "number", "integer", "integer", "color", "on/off", "text", "choice", "key", "button"}; return n[static_cast<int>(t)]; }
static std::string show(const SettingValue& v, const Setting& s) {
    if (s.type == SettingType::Button) return "";
    return std::visit([&](const auto& x) -> std::string {
        using T = std::decay_t<decltype(x)>;
        if constexpr (std::is_same_v<T, bool>) return x ? "on" : "off";
        else if constexpr (std::is_same_v<T, std::string>) return x.empty() ? "empty" : cell(x);
        else if constexpr (std::is_same_v<T, Color>) return std::format("rgba({}, {}, {}, {:.2g})", static_cast<int>(x.r * 255 + 0.5f), static_cast<int>(x.g * 255 + 0.5f), static_cast<int>(x.b * 255 + 0.5f), x.a);
        else if constexpr (std::is_arithmetic_v<T>) {
            if (s.type == SettingType::Keybind) return static_cast<int>(x) == 0 ? std::string("none") : cell(sdk::keyName(static_cast<int>(x)));
            if (s.type == SettingType::Enum) { const auto i = static_cast<std::size_t>(x); return s.options && i < s.options->entries.size() ? cell(s.options->entries[i].name) : std::format("{}", i); }
            return std::format("{:g}", static_cast<double>(x));
        } else return "";
    }, v);
}
static const std::set<std::string> common{"enabled", "favorite", "Key", "Visible", "Reset settings"};   // every module has them
static void table(std::ofstream& f, const std::vector<Setting*>& settings, bool all) {
    if (!all && std::all_of(settings.begin(), settings.end(), [](const Setting* s) { return common.contains(s->name); })) { f << "No settings of its own.\n\n"; return; }
    f << "| Setting | Type | Default | Range or choices | Description |\n|---|---|---|---|---|\n";
    for (const Setting* s : settings) {
        if (!all && common.contains(s->name)) continue;
        std::string range;
        if (s->type == SettingType::Enum && s->options) for (const auto& e : s->options->entries) range += (range.empty() ? "" : ", ") + cell(e.name);
        else if (static_cast<int>(s->type) <= 3) range = show(s->min, *s) + (s->type == SettingType::Int && s->noMaximum ? " and up" : " to " + show(s->max, *s));
        f << std::format("| {} | {} | {} | {} | {} |\n", cell(s->name), typeName(s->type), show(s->defaultValue, *s), range, cell(s->description));
    }
    f << "\n";
}
int main(int argc, char** argv) {
    const std::string dir = argc > 1 ? argv[1] : "docs"; ModuleManager modules; CommandManager commands;
    std::map<std::string, Module*> sorted; int count = 0; for (const auto& m : modules.modules) sorted[m->getName()] = m.get();
    std::ofstream f(dir + "/modules.md", std::ios::binary);
    f << "# Modules\n\nGenerated from the code by `tools/docgen.cpp`. " << sorted.size() << " modules. See [status.md](status.md) for what works in the game.\n\nEvery module also has: `enabled`, `favorite`, `Key` (shortcut), `Visible` (shown in the Arraylist) and `Reset settings`.\n\n| Module | Description |\n|---|---|\n";
    for (const auto& [name, m] : sorted) { std::string anchor; for (const char c : name) if (c != ' ') anchor += static_cast<char>(std::tolower(static_cast<unsigned char>(c))); f << std::format("| [{}](#{}) | {} |\n", name, anchor, cell(m->description)); }
    f << "\n";
    for (const auto& [name, m] : sorted) {
        f << "## " << name << "\n\n" << cell(m->description) << "\n\n";
        if (const std::string shown = m->getDisplayName(); shown != name && !shown.empty()) f << "Shown in the menu as **" << cell(shown) << "**.\n\n";
        f << "Default key: " << (m->key ? cell(sdk::keyName(m->key)) : std::string("none")) << (m->isHudModule() ? ". Draws on the HUD: move it in the HUD editor." : ".") << "\n\n";
        if (!m->onlyOnServers.empty()) { f << "Only on: "; for (std::size_t i = 0; i < m->onlyOnServers.size(); ++i) f << (i ? ", " : "") << m->onlyOnServers[i]; f << ".\n\n"; }
        table(f, m->settings, false); count += static_cast<int>(m->settings.size());
    }
    std::ofstream c(dir + "/commands.md", std::ios::binary); const std::string prefix(1, sdk::backend().commandPrefix);
    c << "# Commands\n\nGenerated from the code by `tools/docgen.cpp`. Type `" << prefix << "` in the chat to list them; Tab completes. The prefix can be changed with the prefix command.\n\n| Command | Usage | Aliases | Description |\n|---|---|---|---|\n";
    std::map<std::string, Command*> byName; for (const auto& x : commands.commands) byName[x->name] = x.get();
    for (const auto& [name, x] : byName) { std::string others; for (const auto& a : x->aliases) if (a != name) others += (others.empty() ? "" : ", ") + a; c << std::format("| `{}{}` | {} | {} | {} |\n", prefix, name, cell(x->usage), others, cell(x->description)); }
    std::ofstream g(dir + "/global-settings.md", std::ios::binary);
    g << "# Global settings\n\nGenerated from the code by `tools/docgen.cpp`. The \"Global\" tab of the menu. See [status.md](status.md) for those without effect.\n\n"; table(g, globals().settings, true);
    std::printf("%zu modules, %d settings, %zu commands, %zu global settings\n", sorted.size(), count, byName.size(), globals().settings.size());
}
