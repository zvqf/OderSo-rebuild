#pragma once
#include <random>
#include "core/Config.h"
#include "modules/Keystrokes.h"
// Replays in the rebuilt menu the scenarios played by the original DLL (work/scen.py): a series of actions separated by ";".
struct MenuProbe {
    static std::string state(const Menu& m, const std::string& config) {
        auto& cc = *static_cast<CustomCrosshair*>(ModuleManager::instance->find("CustomCrosshair"));
        std::uint32_t crc = ~0u;
        for (int i = 0; i < CustomCrosshair::Bytes; ++i) { crc ^= cc.drawing[i]; for (int j = 0; j < 8; ++j) crc = crc >> 1 ^ (crc & 1 ? 0xedb88320u : 0); }
        const auto four = [](const Color& c) { return g(c.r) + " " + g(c.g) + " " + g(c.b) + " " + g(c.a); };
        char hex[16]; std::snprintf(hex, 16, "%08x", ~crc);
        const auto* menu = ModuleManager::instance->find("ClickGui");
        return std::format("etat onglet {} avant {} choix {} defil {} grille {} molette {} attend {} saisie {} [{}] curseur {} liste {} couleur {} barre {} glisse {} {} {} {} {} {} menu {} lignes {} {} taille {} dessin {} encre {} config {}",
            int(m.tab), int(m.previous), m.selected ? m.selected->getName() : "-", m.settingScroll, g(m.gridScroll), m.pendingWheel, int(m.waitingKey), int(m.searching), m.search, int(m.caret), g(m.listTop),
            m.edited ? four(*m.edited) : "-", int(m.barDrag), int(m.dragSquare), int(m.dragHue), int(m.dragAlpha), int(m.gridSquare), int(m.gridHue), int(m.gridAlpha), int(menu->enabled), int(m.middleX), int(m.middleY), cc.gridSize, hex, four(cc.ink), config);
    }
};

static std::string menuValue(const Setting& s) {
    switch (s.type) {
        case SettingType::Bool: return *static_cast<bool*>(s.value) ? "1" : "0";
        case SettingType::Float: return g(*static_cast<float*>(s.value));
        case SettingType::Color: { const Color& c = *static_cast<Color*>(s.value); return g(c.r) + " " + g(c.g) + " " + g(c.b) + " " + g(c.a); }
        case SettingType::String: case SettingType::Button: return "";
        default: return std::to_string(*static_cast<int*>(s.value));
    }
}
// Everything a click can change in the modules: one line per value that differs from the starting one.
static std::map<std::string, std::string> menuValues(const Row& names) {
    std::map<std::string, std::string> v; int n = 0;
    const auto add = [&](const std::string& who, const std::vector<Setting*>& list) { for (Setting* s : list) v[std::format("{:05} {}={}", n++, who, s->name)] = menuValue(*s); };
    for (auto& name : names) {
        Module* m = ModuleManager::instance->find(name);
        v[std::format("{:05} {}", n++, name)] = std::string(m->enabled ? "1" : "0") + (m->favorite ? " 1" : " 0") + (m->isHudModule() ? " " + g(static_cast<HudModule*>(m)->x) + " " + g(static_cast<HudModule*>(m)->y) + " " + std::to_string(static_cast<HudModule*>(m)->anchor.selected) + " " + (static_cast<HudModule*>(m)->centeredHorizontally ? "1" : "0") + (static_cast<HudModule*>(m)->centeredVertically ? "1" : "0") : "");
        add(name, m->settings);
    }
    add("client", globals().settings);
    return v;
}

static Row playMenu(ModuleManager& mm, const std::string& script, const Row& names, int* player) {
    auto all = std::move(mm.modules); mm.modules.clear(); std::vector<int> from;      // the same modules, in the same order
    for (auto& n : names) for (size_t i = 0; i < all.size(); ++i) if (all[i] && all[i]->getName() == n) { mm.modules.push_back(std::move(all[i])); from.push_back(int(i)); break; }
    sdk::Backend& b = sdk::backend(); const sdk::Backend kept = b; b = sdk::Backend{}; Row out; std::vector<int> down; bool exists = false; const auto dir = std::filesystem::temp_directory_path() / ("oderso_menu_test" + std::to_string(std::random_device{}())) / "Configs"; std::filesystem::remove_all(dir); std::filesystem::create_directories(dir); Config::instance().name = "default"; Config::instance().reminded = false;
    for (auto& m : mm.modules) { for (Setting* s : m->settings) if (s->type != SettingType::Button) { s->reset(); s->dragging = false; if (s->type == SettingType::Enum) s->min = false; } m->enabled = m->getName() == "ClickGui"; m->favorite = false; m->visible = true; if (m->isHudModule()) { auto& h = static_cast<HudModule&>(*m); h.x = h.y = -1; h.anchor.selected = 0; h.centeredHorizontally = h.centeredVertically = false; } }
    for (Setting* s : globals().settings) if (s->type != SettingType::Button) { s->reset(); s->dragging = false; if (s->type == SettingType::Enum) s->min = false; }
    auto& gui = *static_cast<ClickGui*>(mm.find("ClickGui")); gui.progress0 = gui.progress1 = gui.progress2 = 0; gui.opening = false;
    auto& cc = *static_cast<CustomCrosshair*>(mm.find("CustomCrosshair")); cc.gridSize = 16; cc.ink = {1, 1, 1, 1}; cc.reload = cc.fromImage = cc.waitRelease = false; std::memset(cc.drawing, 0, 0x4000); std::memset(cc.current, 0, 0x4000);
    static_cast<Keystrokes*>(mm.find("Keystrokes"))->keyColors.fill({1, 1, 1, 1});
    b.localPlayer = player; b.gui = {640, 360, 2, 0.5f}; b.guiWidthPixels = 1280; b.mouseX = b.mouseY = 2; b.clockMillis = b.timeMillis = 5000; b.fps = 60; b.localTime = {2026, 1, 8, 0, 0, 0};
    b.fontHeight = [](float z, int f) { return (f == 6 ? 5.51f : 8.0f) * z; }; b.textWidth = [](const std::string& s, float z, int f) { return s.size() * 5.5f * z + (f == 6); }; b.textHeight = [](float z, int f) { return 9 * z + (f == 6); };
    b.draw = [&](const std::string& op, const std::vector<float>& v, std::string s) {
        std::string o = op; for (float x : v) o += " " + g(x);
        for (size_t p; (p = s.find('\n')) != s.npos;) s.replace(p, 1, "\\n");
        if (!s.empty() || op.starts_with("texte")) o += " " + s;
        out.push_back(o);
    };
    b.keyName = [](int q) { return "K" + std::to_string(q); }; b.gameKey = [](int a) { return 65 + a; }; b.keyDown = [&](int q) { return std::find(down.begin(), down.end(), q) != down.end(); };
    b.log = [&](const std::string& s) { out.push_back("chat " + s); }; b.clipboard = [&](const std::string& s) { out.push_back("clip " + s); return true; };
    b.openFolder = [&](const std::string&) { out.push_back("dossier"); return true; }; b.fileExists = b.pathExists = [&](const std::string&) { return exists; }; b.gifFrame = [](const std::string&) { return std::string("#1"); };
    Menu& menu = Menu::instance(); menu = Menu{}; std::map<Setting*, bool> fresh;       // the settings marked "NEW" originally
    for (Setting* s : globals().settings) fresh[s] = s->isNew;
    for (auto& m : mm.modules) for (Setting* s : m->settings) fresh[s] = s->isNew;
    const auto start = menuValues(names); auto last = start;
    for (auto& step : split(script, ';')) try {
        if (std::getenv("MENU_PAS")) { std::printf("  %s\n", step.c_str()); std::fflush(stdout); }
        auto a = split(step, ' '); const std::string c = a[0]; const auto F = [&](size_t i) { return i < a.size() ? float(std::atof(a[i].c_str())) : 0.0f; }; const auto I = [&](size_t i) { return int(F(i)); };
        const std::string rest = step.size() > c.size() ? step.substr(c.size() + 1) : "";
        if (c == "m") { b.mouseX = float(int(F(1) * 2)); b.mouseY = float(int(F(2) * 2)); menu.moved(); }
        else if (c == "b") { if (I(1) < 3) b.mouseDown[I(1) - 1] = I(2) != 0; menu.button(I(1), I(2) != 0); }
        else if (c == "k") { const size_t at = out.size(); bool cancel = false; menu.key(I(1), true, cancel); out.insert(out.begin() + std::ptrdiff_t(at), std::string("touche ") + (cancel ? "1" : "0")); }
        else if (c == "w") menu.wheel(I(1) != 0);
        else if (c == "d") { down.clear(); for (size_t i = 1; i < a.size(); ++i) if (!a[i].empty()) down.push_back(I(i)); }
        else if (c == "t") b.clockMillis = b.timeMillis = I(1);
        else if (c == "e") exists = I(1) != 0;
        else if (c == "tab") menu.tab = Menu::Tab(I(1));
        else if (c == "conf") { b.dataFolder = dir.parent_path().string() + "\\"; for (auto& n : split(rest, ',')) std::ofstream(dir / (n == "notes" ? "notes.txt" : n + ".conf")) << "{}"; }
        else if (c == "sel") menu.selected = mm.find(a[1]);
        else if (c == "on") mm.find(a[1])->enabled = I(2) != 0;
        else if (c == "fav") mm.find(a[1])->favorite = I(2) != 0;
        else if (c == "at") { auto& h = *static_cast<HudModule*>(mm.find(a[1])); h.x = F(2); h.y = F(3); }
        else if (c == "cross") cc.startEditing(), menu.show(Menu::CrosshairEditor);
        else if (c == "new" || c == "set") {
            const size_t q = rest.find(c == "new" ? ' ' : '='); const std::string who = rest.substr(0, q); std::string name = rest.substr(q + 1), v;
            if (c == "set") { const size_t z = name.find('='); v = name.substr(z + 1); name = name.substr(0, z); }
            for (Setting* s : who == "client" ? globals().settings : mm.find(who)->settings) if (s->name == name) {
                if (c == "new") s->isNew = true;
                else if (s->type == SettingType::Color) { auto p = split(v, ','); float f[4]; for (int i = 0; i < 4; ++i) f[i] = float(std::atof(p[i].c_str())); std::memcpy(s->value, f, 16); }
                else if (s->type == SettingType::Float) *static_cast<float*>(s->value) = float(std::atof(v.c_str()));
                else if (s->type == SettingType::Bool) *static_cast<bool*>(s->value) = v == "1";
                else *static_cast<int*>(s->value) = std::atoi(v.c_str());
                break;
            }
            last = menuValues(names);
        }
        else if (c == "f") {
            b.lastMatrix = {}; menu.draw(); out.push_back(MenuProbe::state(menu, Config::instance().name));
            auto now = menuValues(names); for (auto& [key, v] : now) if (v != last[key]) out.push_back("valeur " + key.substr(6) + " " + v);
            last = std::move(now);
        }
    } catch (const std::exception& e) { out.push_back(step + " : " + e.what()); }
    for (auto& [s, was] : fresh) s->isNew = was;
    menu = Menu{}; std::filesystem::remove_all(dir.parent_path());
    for (size_t i = 0; i < from.size(); ++i) all[size_t(from[i])] = std::move(mm.modules[i]);
    mm.modules = std::move(all); b = kept;
    return out;
}
// first different line, or "pareil"
static std::string compareMenu(const Row& got, const Row& want, const std::string& name) {
    for (size_t i = 0; i < std::max(got.size(), want.size()); ++i) {
        const std::string a = i < got.size() ? got[i] : "(rien)", b = i < want.size() ? want[i] : "(rien)"; const Row x = split(a, ' '), y = split(b, ' ');
        bool ok = x.size() == y.size(); for (size_t j = 0; ok && j < x.size(); ++j) ok = same(x[j], y[j]);
        if (ok) continue;
        std::string s = name + " ligne " + std::to_string(i) + "/" + std::to_string(want.size()) + "\n     avant   : " + (i ? got[i - 1] : "") + "\n     obtenu  : " + a + "\n     attendu : " + b;
        return s;
    }
    return "pareil";
}
