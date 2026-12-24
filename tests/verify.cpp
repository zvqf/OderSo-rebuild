#include <format>
#include <filesystem>
// Compares the rebuilt code with the values recorded by emulating the original DLL (reference.tsv).
// Usage: verifier reference.tsv
#include <array>
#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <fstream>
#include <map>
#include <sstream>
#include "commands/CommandManager.h"
#include "core/GlobalSettings.h"
#include "core/HudModule.h"
#include "core/Menu.h"
#include "core/Memory.h"
#include "core/ModuleManager.h"
#include "modules/TextHotkey.h"
#include "modules/CustomCrosshair.h"
#include "modules/Nick.h"
#include "modules/ArrowsCount.h"
#include "modules/CPS.h"
#include "modules/ComboCounter.h"
#include "modules/CustomHitSound.h"
#include "modules/BulletHell.h"
#include "modules/DebugUtils.h"
#include "modules/Schematica.h"
#include "modules/HiveUtils.h"
#include "modules/RenderDistance.h"
#include "modules/Minimap.h"
#include "modules/PotionCount.h"
#include "modules/ReachDisplay.h"
#include "modules/Stopwatch.h"
#include "modules/TotemCount.h"
#include "modules/Zoom.h"
#include "modules/Waypoints.h"
#include "modules/BlockOverlay.h"
#include "modules/ShulkerPreview.h"
#include "modules/ClickGui.h"
#include "modules/Subtitles.h"
#include "modules/HiveUtils.h"
#include "modules/LightOverlay.h"
#include "modules/PickUp.h"
#include "modules/Schematica.h"
#include "sdk/Game.h"

using Row = std::vector<std::string>;
static std::string esc(const std::string& s) {
    std::string o;
    for (char c : s) switch (c) { case '\\': o += "\\\\"; break; case '\n': o += "\\n"; break; case '\t': o += "\\t"; break; case '\r': o += "\\r"; break; default: o += c; }
    return o;
}
static std::string g(double x) { char b[64]; std::snprintf(b, sizeof b, "%.6g", x); return b; }
static std::string col(const Color& c) { return g(c.r) + "," + g(c.g) + "," + g(c.b) + "," + g(c.a); }
static std::string val(const SettingValue& v) {
    if (auto p = std::get_if<float>(&v)) return g(*p);
    if (auto p = std::get_if<int>(&v)) return std::to_string(*p);
    if (auto p = std::get_if<bool>(&v)) return *p ? "1" : "0";
    if (auto p = std::get_if<Color>(&v)) return col(*p);
    if (auto p = std::get_if<std::string>(&v)) return esc(*p);
    return "";
}
static std::string cur(const Setting& s) {
    switch (s.type) {
        case SettingType::Bool: return *static_cast<bool*>(s.value) ? "1" : "0";
        case SettingType::Float: return g(*static_cast<float*>(s.value));
        case SettingType::Color: return col(*static_cast<Color*>(s.value));
        case SettingType::Enum: return std::to_string(*static_cast<int*>(s.value));
        case SettingType::String: return esc(*static_cast<std::string*>(s.value));
        default: return std::to_string(*static_cast<int*>(s.value));
    }
}
static const char* kind(SettingType t) {
    switch (t) { case SettingType::Bool: return "bool"; case SettingType::Float: return "float"; case SettingType::Int: return "int"; case SettingType::Color: return "color";
        case SettingType::Enum: return "enum"; case SettingType::Keybind: return "keybind"; case SettingType::Button: return "button"; case SettingType::String: return "string"; default: return "?"; }
}
// text equality, or numeric within 2e-5 (the DLL uses fma)
static bool same(const std::string& a, const std::string& b) {
    if (a == b) return true;
    char *x, *y; const double u = std::strtod(a.c_str(), &x), v = std::strtod(b.c_str(), &y);
    return !a.empty() && !b.empty() && !*x && !*y && std::fabs(u - v) <= 2e-5 * std::max(1.0, std::fabs(u));
}
static Row split(const std::string& s, char c) { Row o; std::string x; for (char q : s) if (q == c) { o.push_back(x); x.clear(); } else x += q; o.push_back(x); return o; }
static std::string unesc(const std::string& s) { std::string o; for (size_t i = 0; i < s.size(); ++i) { if (s[i] == '\\' && i + 1 < s.size()) ++i; o += s[i]; } return o; }
static char* raw(void* p) { return static_cast<char*>(p); }
// writes raw "offset:type:value" fields into the rebuilt object
static void pokes(void* m, const std::string& list) {
    for (auto& o : split(list, '|')) if (!o.empty()) {
        auto p = split(o, ':'); char* at = raw(m) + std::stoi(p[0]);
        if (p[1] == "f") { const float f = float(std::atof(p[2].c_str())); std::memcpy(at, &f, 4); }
        else { const long long n = p[2] == "True" ? 1 : p[2] == "False" ? 0 : std::atoll(p[2].c_str()); std::memcpy(at, &n, p[1] == "q" ? 8 : p[1] == "i" || p[1] == "4" ? 4 : 1); }
    }
}
#include "menu.h"
static void assign(Module& m, const Row& list) {
    for (auto& it : list) {
        const size_t e = it.rfind('='); const std::string n = it.substr(0, e), v = unesc(it.substr(e + 1));
        for (Setting* s : m.settings) if (s->value && s->name == n) switch (s->type) {
            case SettingType::Bool: *static_cast<bool*>(s->value) = v == "1"; break;
            case SettingType::Float: *static_cast<float*>(s->value) = float(std::atof(v.c_str())); break;
            case SettingType::Color: { auto c = split(v, ','); *static_cast<Color*>(s->value) = {float(std::atof(c[0].c_str())), float(std::atof(c[1].c_str())), float(std::atof(c[2].c_str())), float(std::atof(c[3].c_str()))}; break; }
            case SettingType::String: *static_cast<std::string*>(s->value) = v; break;
            default: *static_cast<int*>(s->value) = std::atoi(v.c_str());
        }
    }
}
static std::string canon(const Json& j) {
    if (j.isObject()) { std::string o = "{"; for (auto& [k, v] : j.object()) o += (o.size() > 1 ? "," : "") + Json(k).dump() + ":" + canon(v); return o + "}"; }
    if (j.isArray()) { std::string o = "["; for (auto& v : j.array()) o += (o.size() > 1 ? "," : "") + canon(v); return o + "]"; }
    const std::string d = j.dump();
    return !j.isString() && d.find_first_of(".e") != std::string::npos && d != "true" && d != "false" ? g(j.number<double>()) + "f" : d;
}
template <class T> T& mod(ModuleManager& m, const char* n) { return *static_cast<T*>(m.find(n)); }

struct FakeGame final : BulletHell::Game {
    bool alone = false; std::vector<std::string>* ops = nullptr;
    void render(double s) override { auto& b = sdk::backend(); if (!(sdk::draw::matrix() == b.lastMatrix)) { b.lastMatrix = sdk::draw::matrix(); b.draw("matrice", std::vector<float>(b.lastMatrix.m, b.lastMatrix.m + 16), ""); } ops->push_back("jeu " + g(s)); } bool pausesAlone() override { return alone; }
};
struct FakeRenderer final : DebugUtils::Renderer {   // records the calls received
    int id = 0; bool on = true, f = true, t = false, l = false; sdk::Mesh m1, m2; std::vector<std::string>* ops = nullptr;
    void say(const char* s) { ops->push_back(std::string(s) + " " + std::to_string(id)); }
    bool available() override { return on; } void refresh() override { say("rafraichir"); } void tick() override { say("pret"); } void frame() override { say("image"); }
    void build(const DebugUtils::Blocks& b, BlockPos p) override { ops->push_back("construire " + std::to_string(id) + " " + std::to_string(p.x) + " " + std::to_string(p.y) + " " + std::to_string(p.z) + " " + std::to_string(b.size.x) + " " + std::to_string(b.size.y) + " " + std::to_string(b.size.z) + " " + std::to_string(b.floor)); }
    bool hasFaces() override { return f; } bool hasLabels() override { return t; } bool hasLines() override { return l; }
};
int main(int argc, char** argv) {
    std::ifstream in(argc > 1 ? argv[1] : "tests/reference.tsv");
    if (!in) { std::puts("reference introuvable"); return 2; }
    ModuleManager mm; CommandManager cm; auto& b = sdk::backend();
    int player = 0; b.localPlayer = &player;
    std::map<std::string, std::pair<int, int>> score; int shown = 0;
    std::string line;
    while (std::getline(in, line)) {
        Row r; std::stringstream ss(line + "\t"); for (std::string f; std::getline(ss, f, '\t');) r.push_back(f);
        auto I = [&](size_t i) { return std::atoi(r[i].c_str()); };
        auto F = [&](size_t i) { return static_cast<float>(std::atof(r[i].c_str())); };
        const std::string& k = r[0]; Row got, want;
        auto expect = [&](size_t from) { want.assign(r.begin() + from, r.end()); };
        if (k == "MODULE") {
            Module* m = mm.find(r[1]); expect(2);
            if (m) got = {std::to_string(m->key), std::to_string(int(m->category)), esc(m->description), esc(m->getName()), esc(m->getTranslationKey()), std::to_string(m->settings.size())};
        } else if (k == "SETTING") {
            Module* m = mm.find(r[1]); expect(3);
            if (m && size_t(I(2)) < m->settings.size()) {
                const Setting& s = *m->settings[I(2)]; std::string opt;
                if (s.type == SettingType::Enum) for (auto& e : s.options->entries) opt += (opt.empty() ? "" : "|") + esc(e.name) + "=" + std::to_string(e.value);
                char* at = s.type == SettingType::Enum ? reinterpret_cast<char*>(s.options) : static_cast<char*>(s.value);
                std::string where = "-1";
                if (at) where = std::to_string(at - reinterpret_cast<char*>(m));
                if (r[1] == "DebugUtils" && at) {
                    auto& rs = static_cast<DebugUtils*>(m)->renderers;
                    for (size_t i = 0; i < rs.size(); ++i) { const auto d = at - reinterpret_cast<char*>(rs[i]); if (d >= 0 && d < 320 && r[6].starts_with(std::to_string(i) + ":" + std::to_string(d))) where = std::to_string(i) + ":" + std::to_string(d); }
                }
                got = {kind(s.type), esc(s.name), esc(s.description), where, s.type == SettingType::Button ? "" : val(s.defaultValue), s.type == SettingType::Button ? "" : val(s.min), val(s.max), opt, s.isNew ? "1" : "0",
                       s.shownWhen ? "1" : "0", s.type == SettingType::Int && s.noMaximum ? "1" : "0"};
            }
        } else if (k == "WHEN") {
            Module* m = mm.find(r[1]); expect(4); const Setting* s = nullptr;
            for (Setting* q : m->settings) if (esc(q->name) == r[2]) s = q;
            struct Op { char* at; int size; };   // "3.72" = field 72 of the 4th sub-object of DebugUtils
            std::vector<Op> ops;
            for (auto& o : split(r[3], '|')) {
                auto p = split(o, ':'); const size_t dot = p[0].find('.');
                char* at = dot == std::string::npos ? raw(m) + std::stoi(p[0]) : raw(static_cast<DebugUtils*>(m)->renderers[std::stoi(p[0].substr(0, dot))]) + std::stoi(p[0].substr(dot + 1));
                ops.push_back({at, std::stoi(p[1])});
            }
            std::vector<char> saved; for (auto& o : ops) saved.insert(saved.end(), o.at, o.at + o.size);
            std::string out;
            for (auto& t : split(r[4], ' ')) {
                const std::string in = t.substr(0, t.find('=')); auto vs = split(in, ',');
                for (size_t i = 0; i < ops.size(); ++i) { const int x = std::stoi(vs[i]); std::memcpy(ops[i].at, &x, ops[i].size); }
                out += (out.empty() ? "" : " ") + in + "=" + (s && s->shownWhen && s->shownWhen() ? "1" : "0");
            }
            size_t n = 0; for (auto& o : ops) { std::memcpy(o.at, &saved[n], o.size); n += o.size; }
            got = {out};
        } else if (k == "SAVE" || k == "LOAD" || k == "LOADNULL") {
            Module* m = mm.find(r[1]); auto list = split(k == "LOADNULL" ? r[2] : r[2], '|'); Json j;
            if (auto* h = dynamic_cast<HudModule*>(m)) { h->HudModule::x = 12.5f; h->HudModule::y = -3.25f; }
            m->enabled = false;
            if (k != "LOADNULL") { assign(*m, list); m->saveConfig(j); }
            if (k == "SAVE") { expect(3); got = {esc(canon(j))}; }
            else {
                for (Setting* s : m->settings) if (s->value && s->type != SettingType::String && s->name != "enabled") s->reset();
                m->loadConfig(j); std::string o;
                expect(k == "LOAD" ? 3 : 2);
                for (auto& it : split(want[0], '|')) { const std::string n = it.substr(0, it.rfind('=')); for (Setting* s : m->settings) if (s->value && s->name == n) o += (o.empty() ? "" : "|") + n + "=" + cur(*s); }
                got = {o};
                m->resetSettings();
            }
        } else if (k == "HTEXT") {
            auto* t = static_cast<TextHudModule*>(mm.find(r[1])); t->modTextType.selected = I(2); t->brackets = I(3); pokes(t, r[5]);
            const size_t eq = r[4].find('='); const std::string e = r[4].substr(0, eq); auto a = split(r[4].substr(eq + 1), ','); auto A = [&](size_t i) { return std::atoi(a[i].c_str()); };
            if (e == "time") b.localTime = {A(0), A(1), A(2), A(3), A(4), A(5)};
            else if (e == "level") b.levelTime = A(0);
            else if (e == "pos") b.playerPosition = {float(std::atof(a[0].c_str())), float(std::atof(a[1].c_str())), float(std::atof(a[2].c_str()))};
            else if (e == "ping") { b.ping = A(0); b.localWorld = A(1); }
            else if (e == "server") { b.serverName = a[0]; b.serverPort = A(1); }
            else if (e == "dev") { b.device = sdk::InputDevice(A(0)); b.actionDown[0] = b.actionDown[1] = A(1); }
            expect(6); got = {esc(t->getText())}; b.serverName.clear();
        } else if (k == "CMD") {
            Command* c = cm.find(r[1]); std::vector<std::string> out; const auto oldLog = b.log; b.log = [&](const std::string& s) { out.push_back(s); }; b.clipboard = [&](const std::string& s) { out.push_back("CLIP " + s); return true; };
            b.keyName = [](int q) { return "KEY" + std::to_string(q); }; b.fileExists = [](const std::string&) { return false; };
            const size_t eq = r[2].find('='); const std::string e = r[2].substr(0, eq); auto a = eq == std::string::npos ? Row{} : split(r[2].substr(eq + 1), ',');
            Module* keyed = nullptr;
            if (e == "pos") b.playerPosition = {float(std::atof(a[0].c_str())), float(std::atof(a[1].c_str())), float(std::atof(a[2].c_str()))};
            else if (e == "seed") { b.hasLevel = a[0] == "1"; b.seed = std::atoll(a[1].c_str()); }
            else if (e == "host") { b.serverHost = a[0]; b.serverAddress = a[1]; b.serverPort = std::stoi(a[2]); }
            else if (e == "dodge") mod<HiveUtils>(mm, "HiveUtils").dodgedMaps = a;
            else if (e == "key") { keyed = mm.find(a[0]); keyed->key = 75; }
            auto args = split(r[3], '|'); if (args[0] == "0") args.resize(1); args[0] = r[1];
            for (auto& x : args) x = unesc(x);
            try { const bool ok = c->execute(args); out.push_back(ok ? "ret 1" : "ret 0"); } catch (const std::exception&) { out.push_back("THROW"); }
            if (keyed) { out.push_back("key " + std::to_string(keyed->key)); keyed->key = 0; mm.find("ClickGui")->key = 76; }
            std::string o; for (auto& x : out) o += (o.empty() ? "" : "¤") + x;
            expect(4); got = {esc(o)}; b.log = oldLog; b.hasLevel = true;
        } else if (k == "CMD2") {
            // command, situation (key=value;...), arguments, then what it prints and the state it leaves
            const sdk::Backend kept = b; Command* c = cm.find(r[1]); std::vector<std::string> out; std::map<std::string, std::string> env;
            for (auto& q : split(r[2], ';')) if (const size_t eq = q.find('='); eq != std::string::npos) env[q.substr(0, eq)] = q.substr(eq + 1);
            b = sdk::Backend{}; int player = 0; b.localPlayer = &player; b.dataFolder = "D:\\"; b.dimension = 2; b.worldName = env["world"];
            b.log = [&](const std::string& s) { out.push_back(s); }; b.clipboard = [&](const std::string& s) { out.push_back("CLIP " + s); return true; };
            const bool exist = env["exist"] == "1"; const auto seen = [&, exist](const std::string& s) { out.push_back("EXISTE " + s); return exist; };
            b.fileExists = [=](const std::string& p) { return seen("Images\\" + p); }; b.soundExists = [=](const std::string& p) { return seen("D:\\Audio\\" + p); };
            b.pathExists = [&, seen](const std::string& p) { return seen(p + (r[1] == "panorama" ? " dossier" : "")); };
            if (env.count("pos")) { auto v = split(env["pos"], ','); b.playerPosition = {std::stof(v[0]), std::stof(v[1]), std::stof(v[2])}; }
            auto args = split(r[3], '|'); if (args[0] == "0") args.resize(1); args[0] = r[1];
            static const std::map<std::string, const char*> owner{{"nick", "Nick"}, {"sethit", "CustomHitSound"}, {"setcrosshair", "CustomCrosshair"}, {"setoverlay", "BlockOverlay"}, {"waypoint", "Waypoints"}, {"dodge", "HiveUtils"}, {"texthotkey", "TextHotkey"}, {"schematica", "Schematica"}};
            Module* m = env.count("mod") ? mm.find(env["mod"]) : owner.count(r[1]) ? mm.find(owner.at(r[1])) : nullptr; if (m) m->enabled = env["en"] == "1";
            const std::filesystem::path list = std::filesystem::temp_directory_path() / "oderso_dodged_test.txt"; const int keyBefore = m ? m->key : 0; std::string dodgedPath;
            if (r[1] == "nick") mod<Nick>(mm, "Nick").nickname.clear();
            if (r[1] == "sethit") mod<CustomHitSound>(mm, "CustomHitSound").sound.clear();
            if (r[1] == "setcrosshair") mod<CustomCrosshair>(mm, "CustomCrosshair").image.clear();
            if (r[1] == "setoverlay") mod<BlockOverlay>(mm, "BlockOverlay").image.clear();
            if (r[1] == "schematica") { auto& s = mod<Schematica>(mm, "Schematica"); s.schematicFile.clear(); s.x = s.y = s.z = s.rot = 0; }
            if (r[1] == "waypoint") { auto& w = mod<Waypoints>(mm, "Waypoints").waypoints; w.clear(); for (auto& q : split(env["wps"], '/')) if (auto v = split(q, ','); v.size() == 6) w[v[0]] = {{std::stof(v[1]), std::stof(v[2]), std::stof(v[3])}, std::stoi(v[4]), {1, 1, 1, 1}, v[5]}; }
            if (r[1] == "dodge") { auto& h = mod<HiveUtils>(mm, "HiveUtils"); h.dodgedMaps.clear(); for (auto& q : split(env["dodged"], ',')) if (!q.empty()) h.dodgedMaps.push_back(q); dodgedPath = h.dodgedFile; h.dodgedFile = list.string(); std::ofstream(list) << "avant\n"; }
            if (r[1] == "texthotkey") { auto& h = mod<TextHotkey>(mm, "TextHotkey").hotkeys; h.clear(); for (auto& q : split(env["keys"], ',')) if (const size_t p = q.find(':'); p != std::string::npos) h[std::stoi(q.substr(0, p))] = q.substr(p + 1); }
            if (r[1] == "playerinfo") for (auto& q : split(env["players"], '/')) if (auto v = split(q, ','); v.size() == 4) b.playerList.push_back({v[1], std::stoll(v[0]), std::stoi(v[2]), v[3]});
            if (r[1] == "bind") m->key = std::stoi(env["key"]);
            try { const bool ok = c->execute(args); out.push_back(ok ? "ret 1" : "ret 0"); } catch (const std::exception&) { out.push_back("THROW"); }
            if (r[1] == "nick") out.push_back("champ '" + mod<Nick>(mm, "Nick").nickname + "'");
            if (r[1] == "sethit") out.push_back("champ '" + mod<CustomHitSound>(mm, "CustomHitSound").sound + "'");
            if (r[1] == "setcrosshair") out.push_back("champ '" + mod<CustomCrosshair>(mm, "CustomCrosshair").image + "'");
            if (r[1] == "setoverlay") out.push_back("champ '" + mod<BlockOverlay>(mm, "BlockOverlay").image + "'");
            if (r[1] == "schematica") { auto& s = mod<Schematica>(mm, "Schematica"); out.push_back(std::format("{} {} {} {} {}", s.schematicFile, s.x, s.y, s.z, s.rot)); s.schematicFile.clear(); s.x = s.y = s.z = s.rot = 0; }
            if (r[1] == "panorama") { out.push_back(b.panorama.name); out.push_back(std::string(b.panorama.active ? "1 " : "0 ") + g(b.panorama.yaw)); }
            if (r[1] == "waypoint") { std::string s; auto& w = mod<Waypoints>(mm, "Waypoints").waypoints; for (auto& [n, x] : w) s += std::format("{}{}/{}/{}/{}/{}/{}/{}/{}/{}/{}", s.empty() ? "" : ",", n, g(x.position.x), g(x.position.y), g(x.position.z), x.dimension, g(x.color.r), g(x.color.g), g(x.color.b), g(x.color.a), x.world); out.push_back(s); w.clear(); }
            if (r[1] == "dodge") {
                auto& h = mod<HiveUtils>(mm, "HiveUtils"); std::string s, now; for (auto& q : h.dodgedMaps) s += (&q == &h.dodgedMaps[0] ? "" : ",") + q; out.push_back(s); h.dodgedMaps.clear();
                { std::ifstream in(list); now.assign(std::istreambuf_iterator<char>(in), {}); } const std::string shown = "OderSoClient\\dodged.txt"; std::vector<std::string> did;
                if (!std::filesystem::exists(list)) did = {"SUPPRIME " + shown}; else if (now.size() > 6 && now.starts_with("avant\n")) did = {"OUVRE " + shown + " 8", "ECRIT " + now.substr(6)}; else if (now != "avant\n") did = {"OUVRE " + shown + " 2", "ECRIT " + now};
                out.insert(out.begin(), did.begin(), did.end()); h.dodgedFile = dodgedPath; std::error_code e; std::filesystem::remove(list, e);
            }
            if (r[1] == "texthotkey") { auto& h = mod<TextHotkey>(mm, "TextHotkey").hotkeys; if (args.size() == 2 && args[1] == "list" && out.size() > 3) std::sort(out.begin() + 1, out.end() - 1); std::string s; for (auto& [q, x] : std::map<int, std::string>(h.begin(), h.end())) s += std::format("{}{}:{}", s.empty() ? "" : ",", q, x); out.push_back(s); h.clear(); }
            if (r[1] == "bind") out.push_back("key " + std::to_string(m->key));
            if (m) { m->enabled = false; m->key = keyBefore; }
            std::string o; for (auto& x : out) o += (&x == &out[0] ? "" : "¤") + x; for (size_t p = 0; (p = o.find('\n', p)) != std::string::npos;) o.replace(p, 1, "\\n");
            expect(4); got = {o}; b = kept;
        } else if (k == "STATE") {
            Module* m = mm.find(r[1]); const size_t eq = r[4].find('='); const std::string e = r[4].substr(0, eq); auto a = eq == std::string::npos ? Row{} : split(r[4].substr(eq + 1), ',');
            auto A = [&](size_t i) { return i < a.size() ? std::atoi(a[i].c_str()) : 0; }; std::vector<std::string> logs; const auto oldLog = b.log; b.log = [&](const std::string& s) { logs.push_back(s); };
            sdk::IntOption opt[3]; bool refreshed = false; std::string patches; int now = 5000;
            b.refreshGuiScale = [&] { refreshed = true; }; memory::backend().resolve = [](std::uint32_t) { return std::uintptr_t(1); };
            memory::backend().write = [&](std::uintptr_t, std::span<const std::uint8_t> d) { patches += "w"; for (auto x : d) { char h[3]; std::snprintf(h, 3, "%02x", x); patches += h; } };
            pokes(m, r[5]);
            if (e == "mf") { b.moveFlags = std::uint16_t(A(0)); b.device = sdk::InputDevice(A(1)); for (int i : {0, 1}) b.actionKey[i] = b.actionButton[i] = b.actionButton2[i] = A(2); }
            else if (e == "level") b.levelTime = A(0); else if (e == "hurt") { b.hurtTime = short(A(0)); now = A(1); }
            else if (e == "rd") { b.deferred = A(0); b.rayTracing = A(1); for (int i = 0; i < 3; ++i) opt[i] = {90 + i, 2 + i, A(2)}; auto& d = static_cast<RenderDistance&>(*m); d.viewDistance = opt; d.rayTracedViewDistance = opt + 1; d.deferredViewDistance = opt + 2; }
            b.clockMillis = now; auto g3 = split(r[3], ','); const int p0 = g3.empty() || g3[0].empty() ? 0 : std::stoi(g3[0]); const bool dn = g3.size() > 1 && g3[1] == "1"; bool cancel = false, hasCancel = false; Vec2 sz; bool hasSize = false;
            switch (I(2)) {
                case 10: m->onKeyEvent(p0, dn, &cancel); hasCancel = true; break;
                case 31: m->onMouseEvent(p0, dn, &cancel); hasCancel = true; break;
                case 33: m->onControllerEvent(p0, dn, &cancel); hasCancel = true; break;
                case 12: m->onDisable(); break; case 13: m->onFrame(); break; case 8: m->onTick(); break;
                case 42: sz = static_cast<HudModule*>(m)->getSize(); hasSize = true; break;
            }
            for (auto& o : split(r[6], '|')) if (!o.empty()) {
                auto p = split(o, ':'); char* at = raw(m) + std::stoi(p[0]);
                got.push_back(p[1] == "f" ? g(*reinterpret_cast<float*>(at)) : p[1] == "i" ? std::to_string(*reinterpret_cast<int*>(at)) : p[1] == "q" ? std::to_string(*reinterpret_cast<std::int64_t*>(at)) : std::to_string(int(*reinterpret_cast<unsigned char*>(at))));
            }
            if (hasCancel) got.push_back(cancel ? "c1" : "c0");
            if (hasSize) { got.push_back(g(sz.x)); got.push_back(g(sz.y)); }
            else if (e == "rd") { for (auto& o : opt) got.push_back(std::to_string(o.value)); got.insert(got.end(), logs.begin(), logs.end()); }
            else if (r[1] == "GuiScaleChanger") got.push_back(refreshed ? "r1" : "r0");
            else if (r[1] == "CustomCrosshair") got.push_back(patches);
            else if (e == "mf") got.push_back("m" + std::to_string(b.moveFlags));
            want = split(r[7], '|'); if (e != "mf" && !want.empty() && want.back().size() > 1 && want.back()[0] == 'm') want.pop_back();
            if (want.size() == 1 && want[0].empty() && got.empty()) want.clear();
            b.log = oldLog; b.clockMillis = 0; b.refreshGuiScale = {}; memory::backend() = {}; m->enabled = false;
        } else if (k == "DRAW") {
            // a method, everything it draws / writes / prints in order, then the state of the requested fields
            Module* m = mm.find(r[1]); const sdk::Backend kept = b; m->resetSettings();
            const bool scene = r[1] == "Schematica" && r[2] == "15"; std::unique_ptr<Schematica> own; if (scene) { own = std::make_unique<Schematica>(); m = own.get(); }
            struct Shape { int layer = 5; bool model = false; std::vector<std::array<double, 7>> cubes; }; std::vector<Shape> shapes; std::vector<std::shared_ptr<sdk::BlockEntity>> placed; Row frames; std::optional<sdk::Schematic> file; bool portalReady = true; int terrain = 0;
            std::vector<std::string> ops; std::vector<std::unique_ptr<sdk::BlockView>> kinds; Schematica* schematic = nullptr; BulletHell* bullets = nullptr; sdk::UIControl control; bool hasControl = false; std::vector<int> down; const bool shortWrites = r[1] == "LowBob";
            std::map<std::string, size_t> ids; int before = 0; bool hoverTest = false; std::vector<unsigned char*> texts; static std::map<int, std::array<unsigned char, 0x60>> options;
            b = sdk::Backend{}; b.localPlayer = &player; b.gui = {640, 360, 2, 0.5f}; b.guiWidthPixels = 1280; b.mouseX = b.mouseY = -500; b.clockMillis = 5000;
            b.fontHeight = [](float z, int f) { return (f == 6 ? 5.51f : 8.0f) * z; }; b.textWidth = [](const std::string& s, float z, int f) { return s.size() * 5.5f * z + (f == 6); }; b.textHeight = [](float z, int f) { return 9 * z + (f == 6); };
            b.draw = [&](const std::string& op, const std::vector<float>& v, std::string s) { std::string o = op; if (op == "memorise" || op.starts_with("rejoue")) { const size_t q = s.find(' '); const auto n = ids.emplace("maille " + s.substr(0, q), ids.size() + 1).first->second; s = std::to_string(n) + (q == s.npos ? "" : s.substr(q)); } for (float x : v) o += " " + g(x); if (!s.empty() || op.starts_with("texte")) o += " " + s; ops.push_back(o); };
            b.keyName = [](int q) { return "K" + std::to_string(q); }; b.gameKey = [](int a) { return 65 + a; }; b.keyDown = [&](int q) { return std::find(down.begin(), down.end(), q) != down.end(); };
            b.log = [&](const std::string& s) { ops.push_back("log " + s); }; b.clipboard = [&](const std::string& s) { ops.push_back("clip " + s); return true; };
            b.rebuildAllChunks = [&] { ops.push_back("chunks"); }; b.rebuildChunk = [&](int x, int y, int z) { ops.push_back("chunk " + std::to_string(x) + " " + std::to_string(y) + " " + std::to_string(z)); };
            b.alignChatStack = [&](bool q) { ops.push_back(q ? "pile 1" : "pile 0"); }; b.setPartyOverlay = [&](bool q) { ops.push_back(q ? "groupe 1" : "groupe 0"); }; b.grabMouse = [&] { ops.push_back("mouse"); };
            memory::backend().resolve = [](std::uint32_t q) { return std::uintptr_t(q) << 12; };
            memory::backend().read = [](std::uintptr_t, std::span<std::uint8_t> o) { for (size_t i = 0; i < o.size(); ++i) o[i] = std::uint8_t(0xA0 + i); };
            memory::backend().write = [&](std::uintptr_t at, std::span<const std::uint8_t> d) { char h[24]; std::snprintf(h, 24, "octets %llx ", (unsigned long long)at); std::string o = h; if (shortWrites) o += std::to_string(d.size()); else for (auto x : d) { std::snprintf(h, 24, "%02x", x); o += h; } ops.push_back(o); };
            auto stack = [](const std::string& s) -> std::optional<sdk::ItemStack> { auto q = split(s, '*'); if (q[0].empty()) return {}; sdk::ItemStack i; i.name = q[0]; i.count = q.size() > 1 ? std::stoi(q[1]) : 1; i.sword = q.size() > 2 && q[2] == "1"; i.lightLevel = q.size() > 3 ? std::stoi(q[3]) : 0; if (q.size() > 6) { i.maxDamage = std::stoi(q[4]); i.damage = std::stoi(q[5]); i.enchanted = q[6] == "1"; } return i; };
            alignas(16) unsigned char packet[256]{}; bool hasPacket = false; Subtitles* watched = nullptr; LightOverlay* lights = nullptr; PickUp* gains = nullptr; Schematica* blocks = nullptr; mod<Waypoints>(mm, "Waypoints").waypoints.clear();
            const auto sceneItem = [&](const std::string& e, const std::string& v, const Row& a) {   // what only serves Schematica's rendering
                if (e == "formes") {      // layer/model/cube/cube..., cube = x0^y0^z0^x1^y1^z1^tint
                    for (auto& q : a) { auto f = split(q, '/'); Shape x; x.layer = std::stoi(f[0]); x.model = f[1] == "1"; for (size_t i = 2; i < f.size(); ++i) { if (f[i].empty()) continue; auto w = split(f[i], '^'); std::array<double, 7> c{}; for (size_t j = 0; j < 7; ++j) c[j] = std::atof(w[j].c_str()); x.cubes.push_back(c); } kinds[shapes.size()]->layer = std::uint8_t(x.layer); kinds[shapes.size()]->customShape = x.model; shapes.push_back(x); }
                    b.tessellate = [&](const sdk::Tessellation& t, sdk::Geometry& out) {
                        size_t k = 0; while (kinds[k].get() != t.block) ++k; const auto letter = [&](const sdk::BlockView* x) { size_t i = 0; while (kinds[i].get() != x) ++i; return std::string(1, char('a' + i)); };
                        std::string o = std::string(t.model ? "modele " : "bloc ") + letter(t.block) + " " + std::to_string(t.at.x) + "/" + std::to_string(t.at.y) + "/" + std::to_string(t.at.z) + " " + std::to_string(t.layer) + " " + (t.plant ? letter(t.plant) : "-");
                        if (t.fluid) { o += " " + std::to_string(t.fluid->kind) + " " + std::to_string(t.fluid->layer); for (float c : {t.fluid->color.r, t.fluid->color.g, t.fluid->color.b, t.fluid->color.a}) o += " " + g(c); } else o += " -"; ops.push_back(o); int index = 0;
                        for (auto& c : shapes[k].cubes) {
                            const float X0 = float(c[0]), Y0 = float(c[1]), Z0 = float(c[2]), X1 = float(c[3]), Y1 = float(c[4]), Z1 = float(c[5]); const int hue = int(c[6]);
                            const Vec3 f[6][4] = {{{X0, Y0, Z0}, {X1, Y0, Z0}, {X1, Y0, Z1}, {X0, Y0, Z1}}, {{X0, Y1, Z0}, {X0, Y1, Z1}, {X1, Y1, Z1}, {X1, Y1, Z0}}, {{X0, Y0, Z0}, {X0, Y1, Z0}, {X1, Y1, Z0}, {X1, Y0, Z0}}, {{X0, Y0, Z1}, {X1, Y0, Z1}, {X1, Y1, Z1}, {X0, Y1, Z1}}, {{X0, Y0, Z0}, {X0, Y0, Z1}, {X0, Y1, Z1}, {X0, Y1, Z0}}, {{X1, Y0, Z0}, {X1, Y1, Z0}, {X1, Y1, Z1}, {X1, Y0, Z1}}};
                            for (int s = 0; s < 6; ++s, ++index) for (int i = 0; i < 4; ++i) {
                                const float u = float(.1 * hue + (i == 1 || i == 2) * .05), w = float(.2 + (i >= 2) * .05);
                                out.at.push_back({float(double(t.at.x) + f[s][i].x), float(double(t.at.y) + f[s][i].y), float(double(t.at.z) + f[s][i].z)}); out.color.push_back(((hue == 4 ? 0x80000000u : 0xff000000u) | std::uint32_t(hue * 40 + s * 9) * 0x010101u) + std::uint32_t(t.layer) * 0x010101u);
                                out.extra.push_back({0, 1, 0, float(index)}); out.uv.push_back({u, w}); out.uv2.push_back({w / 2, u / 2});
                            }
                        }
                    };
                    b.drawGeometry = [&](const sdk::Baked& q, bool blended) {
                        std::uint32_t c = 0xffffffff; std::string o = blended ? "geometrie transparent " : "geometrie opaque "; auto& z = q.geometry;
                        const auto add = [&](const auto& list) { auto* p = reinterpret_cast<const unsigned char*>(list.data()); for (size_t i = 0; i < list.size() * sizeof(list[0]); ++i) { c ^= p[i]; for (int j = 0; j < 8; ++j) c = c >> 1 ^ (c & 1 ? 0xedb88320u : 0); } };
                        add(z.at); add(z.color); add(z.extra); add(z.uv); add(z.uv2); char h[16]; std::snprintf(h, 16, " %08x", ~c);
                        ops.push_back(o + std::to_string(z.at.size()) + "/" + std::to_string(z.color.size()) + "/" + std::to_string(z.extra.size()) + "/" + std::to_string(z.uv.size()) + "/" + std::to_string(z.uv2.size()) + h);
                    };
                    b.drawBlockEntity = [&](const sdk::BlockEntity& q, const sdk::BlockView* x) {
                        size_t i = 0; while (x && kinds[i].get() != x) ++i; std::string o = std::string("entite ") + (x ? char('a' + i) : '-') + " " + std::to_string(q.position.x) + "/" + std::to_string(q.position.y) + "/" + std::to_string(q.position.z);
                        for (float c : {q.min.x, q.min.y, q.min.z, q.max.x, q.max.y, q.max.z}) o += " " + g(c); ops.push_back(o + " " + std::to_string(q.pairPosition.x) + "/" + std::to_string(q.pairPosition.y) + "/" + std::to_string(q.pairPosition.z) + " " + std::to_string(q.pairFlags));
                    };
                    b.endPortalTexture = [&] { return portalReady; }; b.loadSchematic = [&](const std::string&) { return file; };
                }
                else if (e == "schematique") {  // w/h/d/order/blocks/liquids/readable
                    auto f = split(a[0], '/'); if (f[6] == "1") { file.emplace(); auto& l = *file; l.width = std::uint16_t(std::stoi(f[0])); l.height = std::uint16_t(std::stoi(f[1])); l.length = std::uint16_t(std::stoi(f[2])); l.byColumns = f[3] == "1"; l.ready = true;
                    for (char q : f[4]) l.blocks.push_back(q == '.' ? nullptr : kinds[q - 'a'].get()); for (char q : f[5]) l.liquids.push_back(q == '.' ? nullptr : kinds[q - 'a'].get()); }
                }
                else if (e == "entites") {     // x/y/z/plante/potion/r/v/b/a/teinte/paire
                    Row pairs; for (auto& q : a) { auto f = split(q, '/'); auto x = std::make_shared<sdk::BlockEntity>(); const BlockPos at{std::stoi(f[0]), std::stoi(f[1]), std::stoi(f[2])}; if (f[3] != "-") x->plant = kinds[f[3][0] - 'a'].get(); if (f[4] == "1") x->potion = Color{float(std::atof(f[5].c_str())), float(std::atof(f[6].c_str())), float(std::atof(f[7].c_str())), float(std::atof(f[8].c_str()))};
                        if (std::stoi(f[9]) >= 0) x->dye = std::uint32_t(std::stoi(f[9])); pairs.push_back(f[10]); placed.push_back(x); if (file) { file->entities.push_back({at, x}); file->entityAt.emplace(int(file->index(at)), x.get()); } }
                    for (size_t i = 0; i < pairs.size(); ++i) if (const int q = std::stoi(pairs[i]); q >= 0) placed[i]->pair = placed[q].get();
                }
                else if (e == "portail") portalReady = v == "1";
                else if (e == "images") frames = split(v, ',');
                else return false;
                return true;
            };
            for (auto& it : split(r[4], ';')) {
                const size_t eq = it.find('='); if (eq == std::string::npos) continue;
                const std::string e = it.substr(0, eq), v = it.substr(eq + 1); auto a = split(v, ','); auto A = [&](size_t i) { return i < a.size() ? float(std::atof(a[i].c_str())) : 0.0f; }; const int n = std::atoi(v.c_str());
                if (scene && sceneItem(e, v, a)) continue;
                if (e == "player") { if (!n) b.localPlayer = nullptr; } else if (e == "hud") b.hudVisible = n; else if (e == "screen") b.screenName = v; else if (e == "game") b.inGameScreen = n;
                else if (e == "ui") { control.position = {A(0), A(1)}; control.size = {A(2), A(3)}; hasControl = true; } else if (e == "mouse") { b.mouseX = A(0); b.mouseY = A(1); }
                else if (e == "ms") b.timeMillis = std::atoll(v.c_str()); else if (e == "dt") b.deltaTime = A(0); else if (e == "hive") b.onHive = n; else if (e == "hurt") b.hurtTime = short(n);
                else if (e == "mf") b.moveFlags = std::uint16_t(n); else if (e == "dev") { b.device = sdk::InputDevice(int(A(0))); b.actionDown[0] = b.actionDown[1] = A(1) != 0; } else if (e == "buttons") { b.mouseDown[0] = A(0) != 0; b.mouseDown[1] = A(1) != 0; }
                else if (e == "cps") { b.leftCps = int(A(0)); b.rightCps = int(A(1)); } else if (e == "down") { for (size_t i = 0; i < a.size(); ++i) down.push_back(int(A(i))); } else if (e == "attr") { for (auto& q : a) { const size_t c = q.find(':'); const size_t d = q.rfind('@'); (void)c; b.attributes[q.substr(0, d)] = float(std::atof(q.c_str() + d + 1)); } }
                else if (e == "pos") b.playerPosition = {A(0), A(1), A(2)}; else if (e == "cam") b.cameraMode = n; else if (e == "swing") b.swingProgress = A(0); else if (e == "main") b.mainHand = stack(v); else if (e == "armor") { for (size_t i = 0; i < 4; ++i) b.armor[i] = i < a.size() ? stack(a[i]) : std::nullopt; } else if (e == "effets") { for (auto& q : a) { auto f = split(q, '/'); b.effects.push_back({std::stoi(f[0]), f[1], std::stoi(f[2]), std::stoi(f[3])}); } } else if (e == "off") b.offhand = stack(v);
                else if (e == "inv") { for (auto& q : a) b.inventory.push_back(stack(q)); } else if (e == "biome") { b.biome = a[0]; b.biomeColor = {A(1), A(2), A(3), A(4)}; } else if (e == "fov") b.floatOptions[0x2F] = {A(0), A(1), A(2), A(3)};
                else if (e == "bob") b.boolOptions[0x26] = n; else if (e == "file") { b.fileExists = [n](const std::string&) { return n != 0; }; b.pathExists = b.fileExists; } else if (e == "ping") b.ping = n; else if (e == "yaw") b.playerRotation = {A(0), A(1)}; else if (e == "mode") b.gameMode = n; else if (e == "last") { b.hiveLastGame = a[0]; b.hiveLastQueue = a.size() > 1 ? a[1] : ""; } else if (e == "local") b.localWorld = n;
                else if (e == "level") b.levelTime = n; else if (e == "campos") b.cameraPosition = {A(0), A(1), A(2)}; else if (e == "dim") b.dimension = n; else if (e == "death") { b.deathTime = int(A(0)); if (a.size() > 1) b.deathPosition = BlockPos{int(A(1)), int(A(2)), int(A(3))}; } else if (e == "world") b.worldName = v; else if (e == "skin") b.skinPlayerName = v;
                else if (e == "chat") b.chatMessages = a; else if (e == "wpf") { auto& w = mod<Waypoints>(mm, "Waypoints"); auto q = split(v, '/'); w.enabled = q[0] == "1"; w.interdimensional = q[1] == "1"; w.ignoreWorldCheck = q[2] == "1"; }
                else if (e == "rot") b.playerRotation = {A(0), A(1)};
                else if (e == "smooth") mod<ClickGui>(mm, "ClickGui").roundingSmoothness = 11;
                else if (e == "modules") {     // name/enabled/key/visible/position
                    for (auto& x : mm.modules) { x->enabled = false; x->listPosition = 0; x->visible = true; x->key = 0; }
                    for (auto& q : a) { auto f = split(q, '/'); if (f.size() < 5) continue; Module* x = mm.find(f[0]); x->enabled = f[1] == "1"; x->key = std::stoi(f[2]); x->visible = f[3] == "1"; x->listPosition = float(std::atof(f[4].c_str())); }
                }
                else if (e == "survol") {      // slot/item/name/content/map, content = slot:item+slot:item
                    auto f = split(v, '/'); f.resize(5); hoverTest = true; b.hovered.slot = std::stoi(f[0]); if (!f[1].empty()) { b.hovered.item.emplace(); b.hovered.item->name = f[1]; }
                    b.hovered.label = f[2]; for (auto& c : b.hovered.label) if (c == '~') c = '\n'; b.hovered.mapId = std::atoll(f[4].c_str()); b.hovered.hasItems = f[3] != "-";
                    if (b.hovered.hasItems) for (auto& q : split(f[3], '+')) { auto z = split(q, ':'); if (z.size() == 2) { sdk::ItemStack i; i.name = z[1]; b.hovered.items.push_back({std::stoi(z[0]), i}); } }
                }
                else if (e == "lobby") { b.inventory.assign(36, std::nullopt); if (n >= 0) { b.inventory[n].emplace(); b.inventory[n]->name = "minecraft:pet_egg"; } }
                else if (e == "enligne") b.onlinePlayers = v.empty() ? Row{} : a;
                else if (e == "dossier") b.dataFolder = v; else if (e == "cible") b.actorPosition = [at = Vec3{A(0), A(1), A(2)}](void*) { return at; }; else if (e == "nomson") mod<CustomHitSound>(mm, "CustomHitSound").sound = v; else if (e == "son") { b.soundExists = [&, n](const std::string&) { return n != 0; }; b.playSoundFile = [&](const std::string& s, float z) { ops.push_back("son " + s + " " + g(z)); }; b.pauseSoundFile = [&] { ops.push_back("pause"); }; }
                else if (e == "options") {      // id:value:type
                    options.clear(); for (auto& q : a) { auto w = split(q, ':'); auto& o = options[std::stoi(w[0])]; o[0x10] = (unsigned char)std::stoi(w[1]); o[8] = (unsigned char)std::stoi(w[2]); }
                    b.option = [&](int id) -> void* { const auto i = options.find(id); return i == options.end() ? nullptr : i->second.data(); }; b.optionType = [](const void* o) { return int(static_cast<const unsigned char*>(o)[8]); };
                    b.setBoolOption = [&](int id, bool q) { options[id][0x10] = q; ops.push_back("option " + std::to_string(id) + " " + std::to_string(q)); }; }
                else if (e == "partie") { b.hiveLastGame = a[0]; b.hiveLastQueue = a[1]; }
                else if (e == "evites") mod<HiveUtils>(mm, "HiveUtils").dodgedMaps = v.empty() ? Row{} : a;
                else if (e == "dejavus") mod<HiveUtils>(mm, "HiveUtils").pendingMaps = v.empty() ? Row{} : a;
                else if (e == "invite") mod<HiveUtils>(mm, "HiveUtils").inviter = v;
                else if (e == "groupe") b.partyMessage = [n](const std::string&) { return n != 0; };
                else if (e == "chaines") { hasPacket = true; texts.reserve(8); for (auto& q : split(v, '^')) { const size_t c = q.find(':'); std::string s = q.substr(c + 1); for (char& z : s) if (z == '~') z = ';'; for (size_t z; (z = s.find("`")) != s.npos;) s.replace(z, 1, "="); auto* at = packet + std::stoi(q.substr(0, c)); new (at) std::string(s); texts.push_back(at); } }
                else if (e == "avant") before = n;
                else if (e == "tete") b.headYaw = A(0);
                else if (e == "especes") {     // kinds of blocks: id/data/material/liquid/name/short/key^value^...
                    kinds.clear(); for (auto& q : a) { auto f = split(q, '/'); auto k = std::make_unique<sdk::BlockView>(); k->id = std::stoi(f[0]); k->data = std::stoi(f[1]); k->material = std::stoi(f[2]); k->liquid = f[3] == "1"; k->name = f[4]; k->shortName = f[5]; auto s = f.size() > 6 ? split(f[6], '^') : std::vector<std::string>{}; for (size_t i = 0; i + 1 < s.size(); i += 2) k->states.emplace_back(s[i], s[i + 1]); kinds.push_back(std::move(k)); }
                    b.blockNamed = [&](const std::string& s) -> const sdk::BlockView* { for (auto& k : kinds) if (k->name == s) return k.get(); return nullptr; };
                }
                else if (e == "terrain" && a.size() == 1) {     // seed: block and chunk of each position
                    terrain = n; const auto mix = [&seed = terrain](BlockPos p, int salt) { const int n = seed; return unsigned((std::int64_t(p.x) * 73856093 ^ std::int64_t(p.y) * 83492791 ^ std::int64_t(p.z) * 19349663 ^ (n + salt)) & 0x7fffffff); };
                    b.worldBlock = [&, mix](BlockPos p) -> const sdk::BlockView* { const unsigned k = mix(p, 0) % (kinds.size() * 2 + 1); return k < kinds.size() ? kinds[k].get() : k == kinds.size() * 2 ? nullptr : kinds[0].get(); };
                    b.worldLiquid = [&, mix](BlockPos p) -> const sdk::BlockView* { return kinds[mix(p, 7) % kinds.size()].get(); };
                    b.chunkLoaded = [mix](BlockPos p) { return mix({p.x, 0, p.z}, 3) % 6 != 0; };
                }
                else if (e == "schema") {      // w/h/d/order/blocks/liquids/states
                    auto f = split(a[0], '/'); schematic = &mod<Schematica>(mm, "Schematica"); auto& l = schematic->loaded; l = {}; l.width = std::uint16_t(std::stoi(f[0])); l.height = std::uint16_t(std::stoi(f[1])); l.length = std::uint16_t(std::stoi(f[2])); l.byColumns = f[3] == "1"; l.ready = true;
                    for (char q : f[4]) l.blocks.push_back(q == '.' ? nullptr : kinds[q - 'a'].get()); for (char q : f[5]) l.liquids.push_back(q == '.' ? nullptr : kinds[q - 'a'].get());
                    schematic->status.clear(); for (char q : f[6]) schematic->status.push_back(std::uint8_t(q - '0')); schematic->pending.clear(); schematic->changed.clear(); schematic->toRedraw.clear();
                }
                else if (e == "attente") { for (auto& q : a) { auto f = split(q, '/'); if (f.size() < 6) continue; auto F = [&](size_t i) { return std::stoi(f[i]); }; schematic->pending.push_back({{F(0), F(1), F(2)}, {F(3), F(4), F(5)}}); } }
                else if (e == "changes") { for (auto& q : a) { auto f = split(q, '/'); if (f.size() < 3) continue; schematic->changed.push_back({std::stoi(f[0]), std::stoi(f[1]), std::stoi(f[2])}); } }
                else if (e == "fichier") { schematic = scene ? own.get() : &mod<Schematica>(mm, "Schematica"); schematic->schematicFile = a.empty() ? "" : a[0]; }
                else if (e == "jeu") {         // present/pause only/meshes ready
                    auto f = split(a[0], '/'); auto& w = mod<BulletHell>(mm, "BulletHell"); const int ready = std::stoi(f[2]); int k = 0; bullets = &w;
                    for (auto* q : {&w.square, &w.picture, &w.flippedPicture, &w.orbTopTile, &w.orbLowTile, &w.playerBack, &w.playerFront, &w.face}) { q->id = 2000 + k; q->ready = ready >> k++ & 1; }
                    if (f[0] == "1") { auto q = std::make_shared<FakeGame>(); q->alone = f[1] == "1"; q->ops = &ops; q->selected = 5; w.game = q; } else w.game.reset();
                }
                else if (e == "vise" && split(v, '/').size() > 3) {        // kind/seed/w/h/cape w/cape h/name/geometry/drawable/space/short name/textures
                    auto f = split(v, '/'); f.resize(13); sdk::SkinTarget t; t.nameTag = f[12]; const int kind = std::stoi(f[0]), seed = std::stoi(f[1]); t.player = kind & 2; t.name = f[6]; t.drawable = f[8] == "1"; t.space = f[9]; t.shortName = f[10];
                    const auto fill = [](sdk::Image& i, int w, int h, int s) { i.width = w; i.height = h; i.pixels.resize(size_t(w) * h * 4); for (size_t j = 0; j < i.pixels.size(); ++j) i.pixels[j] = std::uint8_t(j * 7 + s + j / 251); };
                    fill(t.skin.picture, std::stoi(f[2]), std::stoi(f[3]), seed); fill(t.skin.cape, std::stoi(f[4]), std::stoi(f[5]), seed + 9); if (!f[7].empty()) { std::string q = f[7]; for (char& c : q) c = c == '^' ? '"' : c == '~' ? 10 : c; t.skin.geometry = q; }
                    for (auto& q : split(f[11], '+')) if (!q.empty()) { std::string s = q; for (char& c : s) if (c == ':') c = '/'; t.textures.push_back(s); }
                    b.dataFolder = "D:\\OderSo\\"; b.skinTarget = [t, kind](bool self) -> std::optional<sdk::SkinTarget> { if (self || kind & 1) return t; return {}; };
                    b.wearSkin = [&](const sdk::Skin&, bool) { ops.push_back("porte 1"); }; b.createFolder = [&](const std::string& p) { ops.push_back("dossier " + p); };
                    b.clipboard = [&](const std::string& s) { ops.push_back("copie " + s); return true; };
                    b.readPackFile = [](const std::string& p) -> std::optional<std::string> { static const std::map<std::string, std::string> all{{"textures/entity/cow/cow.png", "contenu de la vache"}, {"textures/entity/pig.png", "cochon en png"}, {"textures/entity/pig.png.png", "cochon encore"}, {"textures/mob/wolf.tga", "x"}, {"textures/mob/wolf.png", "un loup un peu plus long"}}; auto i = all.find(p); if (i == all.end()) return {}; return i->second; };
                }
                else if (e == "pris") { auto f = split(v, '+'); b.pathExists = [f](const std::string& p) { return std::find(f.begin(), f.end(), p) != f.end(); }; }
                else if (e == "ecritureko") b.writeFile = [&, n](const std::string& p, const std::string& s, bool binary) {
                    if (n && binary) return false; unsigned c = ~0u; for (unsigned char x : s) { c ^= x; for (int i = 0; i < 8; ++i) c = c & 1 ? c >> 1 ^ 0xEDB88320u : c >> 1; } char h[12]; std::snprintf(h, 12, "%08x", ~c);
                    ops.push_back("fichier " + p + (binary ? " wb " : " texte ") + std::to_string(s.size()) + " " + h); return true; };
                else if (e == "sections") {    // n: seed; states 0 and 7 accepted
                    b.chunkInfo = [n](int x, int z) -> std::optional<sdk::ChunkInfo> { const int k = int(((std::int64_t(x) * 73856093 ^ std::int64_t(z) * 19349663 ^ n) & 0x7fffffff) % 40); if (!k) return {}; sdk::ChunkInfo c; c.states.assign(k == 1 ? 5 : 24, k == 2 ? 3 : k == 3 ? 0 : 7); return c; };
                    b.readBlocks = [&, n](BlockPos p, int side, std::vector<const void*>&) { ops.push_back("blocs " + std::to_string(p.x) + " " + std::to_string(p.y) + " " + std::to_string(p.z) + " " + std::to_string(side)); return n % 5 != 0; };
                }
                else if (e == "affichages") {  // enabled/available/faces/texts/lines/mesh1/mesh2/x/y/z/labels
                    auto& w = mod<DebugUtils>(mm, "DebugUtils"); static std::vector<std::unique_ptr<FakeRenderer>> kept2; kept2.clear(); w.renderers.clear(); int k = 0;
                    for (auto& q : a) { auto f = split(q, '/'); auto F = [&](size_t i) { return float(std::atof(f[i].c_str())); }; auto r = std::make_unique<FakeRenderer>(); r->id = k++; r->m1.id = 1000 + 2 * k; r->m2.id = 1001 + 2 * k; r->ops = &ops; r->enabled = f[0] == "1"; r->on = f[1] == "1"; r->f = f[2] == "1"; r->t = f[3] == "1"; r->l = f[4] == "1"; if (f[5] == "1") r->faces = &r->m1; if (f[6] == "1") r->lines = &r->m2; r->origin = {F(7), F(8), F(9)};
                        for (auto& g2 : split(f[10], '^')) { auto h2 = split(g2, '_'); if (h2.size() < 10) continue; auto H = [&](size_t i) { return float(std::atof(h2[i].c_str())); }; r->labels.push_back({{H(0), H(1), H(2)}, h2[3], {H(4), H(5), H(6), 1}, H(7), h2[8] == "1", h2[9] == "1", h2[10] == "1"}); }
                        w.renderers.push_back(r.get()); kept2.push_back(std::move(r)); }
                }
                else if (e == "carte") {       // pseudo-random world, same formula as the bench
                    b.chunkInfo = [n](int x, int z) -> std::optional<sdk::ChunkInfo> { const int k = int(((std::int64_t(x) * 73856093 ^ std::int64_t(z) * 19349663 ^ n) & 0x7fffffff) % 24); if (!k) return {}; return sdk::ChunkInfo{k == 1 ? 1 : 2, k == 2 ? 23 : 24, k != 3}; };
                    b.mapColors = [&, n](BlockPos p, BlockPos q, int w, int h) -> std::optional<std::vector<std::optional<Color>>> {
                        ops.push_back("carte " + std::to_string(p.x) + " " + std::to_string(p.y) + " " + std::to_string(p.z) + " " + std::to_string(q.x) + " " + std::to_string(q.y) + " " + std::to_string(q.z));
                        std::vector<std::optional<Color>> o(w * h); for (int i = 0; i < w * h; ++i) if ((i * 37 + (p.x >> 4) * 5 + (p.z >> 4) * 11 + 100000) % 197 == 0) o[i] = Color{(i % 32) / 32.0f, (i / 32) / 32.0f, 0.5f, 1};
                        if (((p.x >> 5) + (p.z >> 5) + n) % 7 == 0) return {}; return o;
                    };
                    auto& q = mod<Minimap>(mm, "Minimap"); q.background = q.icon = {}; q.updatedChunks.clear(); q.clearChunks = true;
                }
                else if (e == "touches") { for (auto& q : a) { auto f = split(q, '/'); if (f.size() == 2) mod<Minimap>(mm, "Minimap").updatedChunks.push_back({std::stoi(f[0]), std::stoi(f[1])}); } }
                else if (e == "horloge") b.clockMillis = std::atoll(v.c_str());
                else if (e == "surimage") mod<BlockOverlay>(mm, "BlockOverlay").image = v;
                else if (e == "relache") b.releaseMouse = [&] { ops.push_back("souris 0"); };
                else if (e == "gif") b.gifFrame = [v](const std::string&) { return v; };
                else if (e == "face") b.hit.face = n;
                else if (e == "boite") b.targetBox = sdk::Box{{A(0), A(1), A(2)}, {A(3), A(4), A(5)}};
                else if (e == "aliment") b.mainHandFood = sdk::Food{int(A(0)), A(1), A(2) != 0};
                else if (e == "faim") {   // drawn, effect, x, y, then corners and atlas of the icons, then image
                    auto& q = b.hungerBar; q = {}; q.drawn = A(0) != 0; q.poisoned = A(1) != 0; q.at = {A(2), A(3)};
                    for (int k = 0; k < 10; ++k) q.places[k] = {A(2) - 8.0f * k, A(3) + float(k % 2)};
                    for (int k = 0; k < 6; ++k) q.icons[k / 3][k % 3] = {"faim" + std::to_string(k), {A(4) * float(k), A(5)}, {A(6), A(7)}};
                }
                else if (e == "faimImage") { auto& q = b.hungerBar; q.width = int(A(0)); q.height = int(A(1)); for (char c : a[2]) q.alpha.push_back(c == '1' ? 255 : 0); }
                else if (e == "quat") { for (int k = 0; k < 4; ++k) b.cameraRotation[k] = A(k); b.labelHeight = [](const std::string&) { return 10.0f; };
                    b.toScreen = [](Vec3 p) -> std::optional<Vec2> { if (p.z < -150) return std::nullopt; return Vec2{p.x * 0.5f + 300, p.y * 0.5f + 100}; }; }
                else if (e == "haut") { b.minHeight = int(A(0)); b.maxHeight = int(A(1)); }
                else if (e == "vise") { auto q = split(v, '/'); q.resize(3); b.hit.type = std::stoi(q[0]); b.target.name = q[1]; b.target.shortName = q[1].substr(q[1].find(':') + 1); b.target.nametag = q[2]; b.target.item.name = q[1]; b.target.item.count = 1; }
                else if (e == "attr3") { const char* names[] = {"minecraft:health", "minecraft:horse.jump_strength", "minecraft:movement"}; for (int k = 0; k < 3; ++k) { auto q = split(a[k], '/'); b.target.attributes[names[k]] = {std::stof(q[0]), std::stof(q[1]), std::stof(q[2])}; } }
                else if (e == "packs") b.activePacks = a; else if (e == "icones") { for (auto& q : a) b.packInfos.push_back({q, "dossier"}); } else if (e == "rid") b.localRuntimeId = n; else if (e == "input") b.gameHasInput = n; else if (e == "held") b.gameKeyHeld = [a](int k) { return std::find(a.begin(), a.end(), std::to_string(k)) != a.end(); };
                else if (e == "sub") { auto& q = mod<Subtitles>(mm, "Subtitles"); q.captions.clear(); watched = &q; for (auto& c : a) { auto f = split(c, '/'); if (f.size() < 6) continue; auto N = [&](size_t i) { return float(std::atof(f[i].c_str())); };
                    if (q.captions.empty() || q.captions.back().text != f[0]) { q.captions.emplace_back(); q.captions.back().text = q.captions.back().sound.text = f[0]; } q.captions.back().sound.places.push_back({{N(1), N(2), N(3)}, N(4) != 0, 5000 - std::atoll(f[5].c_str())}); } }
                else if (e == "party") { auto& q = mod<HiveUtils>(mm, "HiveUtils"); q.partyMembers.clear(); for (size_t i = 1; i < a.size(); ++i) q.partyMembers.push_back({a[i].substr(1), a[i][0]}); q.partyLeader = a.empty() ? "" : a[0]; }
                else if (e == "nohead") b.hasHead = [v](const std::string& q) { return q.find(v) == std::string::npos; };
                else if (e == "spots") { lights = &mod<LightOverlay>(mm, "LightOverlay"); lights->spots.clear(); for (auto& q : a) { auto f = split(q, '/'); if (f.size() == 5) lights->spots.push_back({{std::stoi(f[0]), std::stoi(f[1]), std::stoi(f[2])}, {std::uint8_t(std::stoi(f[3])), std::uint8_t(std::stoi(f[4]))}}); } }
                else if (e == "terrain") {     // pseudo-random world, same formula as the bench
                    lights = &mod<LightOverlay>(mm, "LightOverlay"); lights->spots.clear(); const unsigned seed = unsigned(n); const int missing = int(A(1));
                    auto h = [seed](BlockPos p, unsigned k) { unsigned q = unsigned(p.x) * 73856093u ^ unsigned(p.y) * 19349663u ^ unsigned(p.z) * 83492791u ^ seed * 2654435761u ^ k * 40503u; q ^= q >> 13; q *= 0x5bd1e995u; return (q ^ q >> 15); };
                    b.blockAt = [h](BlockPos p) -> std::optional<sdk::WorldBlock> { const unsigned q = h(p, 1) % 100; if (q < 4) return {}; if (q < 55) return sdk::WorldBlock{}; return sdk::WorldBlock{int(1 + q % 7), q % 5 != 0, int(q % 11 == 0 ? 15 : q % 15)}; };
                    b.lightAt = [h](BlockPos p) { return sdk::LightPair{std::uint8_t(h(p, 2) & 15), std::uint8_t(h(p, 3) & 15)}; };
                    b.sectionReady = [missing](int cx, int cz, int) { return !missing || ((cx * 3 + cz * 5) & 7) != missing; };
                }
                else if (e == "actor") {   // bits/x/y/z/width/height/eyes/pitch/yaw/head/target
                    auto f = split(v, '/'); auto N = [&](size_t i) { return float(std::atof(f[i].c_str())); }; const int m = std::stoi(f[0]); sdk::ActorView q; q.id = 7;
                    q.self = m & 1; q.player = m & 2; q.mob = m & 4; q.item = m & 8; q.projectile = m & 16; q.vehicle = m & 32; q.itemFamily = m & 64; q.hiddenType = m & 128; q.invisible = m & 256; q.spectator = m & 512; q.excluded = m & 1024;
                    q.position = {N(1), N(2), N(3)}; q.size = {N(4), N(5)}; q.eyeHeight = N(6); q.rotation = {N(7), N(8)}; if (!f[9].empty()) q.headYaw = N(9); b.targetId = std::stoi(f[10]) ? 7 : 1; b.actors = {q}; }
                else if (e == "gains") { gains = &mod<PickUp>(mm, "PickUp"); gains->entries.clear(); std::vector<sdk::StackChange> L; for (auto& q : a) { auto f = split(q, '/'); if (f.size() == 4) L.push_back({f[0], f[2], std::stoi(f[1]), std::stoi(f[3]), 0}); } b.stackChanges = [L](const void*) { return L; }; }
                else if (e == "liste") { gains = &mod<PickUp>(mm, "PickUp"); gains->entries.clear(); for (auto& q : a) { auto f = split(q, '/'); if (f.size() == 3) gains->entries.push_back({0, std::atoll(f[2].c_str()), std::stoi(f[1]), f[0]}); } }
                else if (e == "schem") { auto& q = mod<Schematica>(mm, "Schematica"); blocks = &q; q.loaded.ready = A(0) != 0; q.loaded.width = std::uint16_t(A(1)); q.loaded.height = std::uint16_t(A(2)); q.loaded.length = std::uint16_t(A(3)); q.changed.clear(); }
                else if (e == "hit") b.hit.type = n; else if (e == "ns") b.steadyNanos = std::atoll(v.c_str()); else if (e == "pkt") { for (size_t i = 0; i + 1 < v.size() && i / 2 < 256; i += 2) packet[i / 2] = (unsigned char)std::stoi(v.substr(i, 2), nullptr, 16); hasPacket = true; }
                else if (e == "wp" || e == "wpn") { auto& list = mod<Waypoints>(mm, "Waypoints"); if (e == "wp") for (auto& q : a) { auto f = split(q, '/'); if (f.size() < 5) continue; const bool full = f.size() >= 9; f.resize(10); list.waypoints[f[0]] = {{float(std::atof(f[1].c_str())), float(std::atof(f[2].c_str())), float(std::atof(f[3].c_str()))}, std::stoi(f[4]), full ? Color{std::stof(f[5]), std::stof(f[6]), std::stof(f[7]), std::stof(f[8])} : Color{1, 1, 1, 1}, f[full ? 9 : 5]}; } else list.ignoreWorldCheck = n; }
                else if (e == "creative") { b.creative = A(0) != 0; b.spectator = A(1) != 0; } else if (e == "sticks") { b.sticks[0] = {A(0), A(1)}; b.sticks[1] = {A(2), A(3)}; } else if (e == "trig") { b.triggers[0] = A(0); b.triggers[1] = A(1); }
            }
            b.sendKey = [&](int q, bool d) { ops.push_back("touche " + std::to_string(q) + " " + std::to_string(d)); }; b.resetMotionBlur = [&] { ops.push_back("flou"); };
            b.openInventory = [&](BlockPos q) { ops.push_back("ouvre " + std::to_string(q.x) + " " + std::to_string(q.y) + " " + std::to_string(q.z)); }; b.closeContainer = [&](int w, int q) { ops.push_back("ferme " + std::to_string(w) + " " + std::to_string(q)); };
            b.notify = [&](const std::string& t, const std::string& m, float s) { ops.push_back("avis " + t + " / " + m + " / " + g(s)); }; b.answerForm = [&](int f, std::optional<int> q) { ops.push_back("formulaire " + std::to_string(f) + " " + (q ? std::to_string(*q) : "-")); };
            b.padDown = b.keyDown; b.chat = [&](const std::string& s) { ops.push_back("envoi " + s); };
            if (hasControl) b.findControl = [&](const std::string& n) { ops.push_back("cherche " + n); return &control; };
            auto* h = dynamic_cast<HudModule*>(m); struct Place { float x, y; bool a, b; int anchor; } place{}; if (h) { place = {h->HudModule::x, h->HudModule::y, h->centeredHorizontally, h->centeredVertically, h->anchor.selected}; h->HudModule::x = h->HudModule::y = -1; h->centeredHorizontally = h->centeredVertically = false; h->anchor.selected = 0; }
            pokes(m, r[5]); const int arg = std::atoi(r[3].c_str()); Vec2 sz; bool hasSize = false;
            // "&offset": the field is a pointer to the interface control
            for (auto& o : split(r[6], '|')) if (o.starts_with("*")) *reinterpret_cast<sdk::UIControl**>(raw(m) + std::stoi(o.substr(1))) = &control;
            for (int i = 0; i < before; ++i) { m->onFrame(); if (I(2) != 13) ops.clear(); }
            switch (I(2)) {
                case 8: m->onTick(); break; case 11: m->onEnable(); break; case 12: m->onDisable(); break; case 13: m->onFrame(); break; case 14: m->onRender14(nullptr); break; case 15:
                    if (frames.empty()) m->onRenderLevel(nullptr);
                    for (size_t f = 0; f < frames.size(); ++f) {
                        for (auto& t : split(frames[f], '+')) {
                            if (t.empty()) continue; auto q = split(t.substr(1), ':');
                            switch (t[0]) {
                                case 'W': { char* at = raw(m) + std::stoi(q[0]); if (q[1] == "f") *reinterpret_cast<float*>(at) = float(std::atof(q[2].c_str())); else if (q[1] == "i") *reinterpret_cast<int*>(at) = std::stoi(q[2]); else *at = char(std::stoi(q[2])); break; }
                                case 'R': own->toRedraw.push_back({std::stoi(q[0]), std::stoi(q[1]), std::stoi(q[2])}); break;
                                case 'S': own->status.clear(); for (char c : q[0]) own->status.push_back(std::uint8_t(c - '0')); break;
                                case 'T': terrain = std::stoi(q[0]); break; case 'V': b.cameraMode = std::stoi(q[0]); break; case 'P': portalReady = q[0] == "1"; break;
                                case 'C': b.cameraPosition = {float(std::atof(q[0].c_str())), float(std::atof(q[1].c_str())), float(std::atof(q[2].c_str()))}; break; case 'O': b.playerRotation = {float(std::atof(q[0].c_str())), float(std::atof(q[1].c_str()))}; break;
                            }
                        }
                        ops.push_back("image " + std::to_string(f)); m->onRenderLevel(nullptr); if (own && own->sorting.valid()) own->sorting.wait();   // the emulated original sorts between two frames
                    }
                    break;
                case 34: m->onAttack(nullptr); break; case 26: m->onTooltip(nullptr, nullptr); break; case 39: h->initPosition(); break; case 40: h->render(); break; case 41: h->renderInEditor(arg != 0); break; case 42: sz = h->getSize(); hasSize = true; break; case 44: ops.push_back(h->shouldRender() ? "1" : "0"); break;
                case 22: case 23: { bool c = false; if (I(2) == 22) m->onSendPacket(packet, &c); else m->onReceivePacket(packet, &c); if (hasPacket) ops.push_back("annule " + std::to_string(c) + " fenetre " + std::to_string(packet[0x30])); break; }
            }
            for (auto* at : texts) reinterpret_cast<std::string*>(at)->~basic_string();
            if (bullets) { if (r[2] == "11") ops.push_back(bullets->game && !dynamic_cast<FakeGame*>(bullets->game.get()) ? "partie neuve" : "rien"); else if (bullets->game) ops.push_back("pause " + std::to_string(bullets->game->paused) + " " + std::to_string(bullets->game->selected)); bullets->game.reset(); }
            if (scene) {
                auto& q = *own; std::string o = q.status.empty() ? "etats" : "etats "; for (auto c : q.status) o += char('0' + c); ops.push_back(o); o = "redessiner"; for (auto& p : q.toRedraw) o += " " + std::to_string(p.x) + "/" + std::to_string(p.y) + "/" + std::to_string(p.z); ops.push_back(o);
                o = q.hidden.empty() ? "caches" : "caches "; for (auto c : q.hidden) o += char('0' + c); ops.push_back(o); o = "parties"; for (auto& p : q.pieces) o += " " + std::to_string(p.first) + "/" + std::to_string(p.count) + "/" + std::to_string(p.at.x) + "/" + std::to_string(p.at.y) + "/" + std::to_string(p.at.z) + "/" + std::to_string(p.layer); ops.push_back(o);
            } else if (schematic) {
                auto& q = *schematic; std::string o = "etats "; for (auto c : q.status) o += char('0' + c); ops.push_back(o); o = "attente"; for (auto& w : q.pending) for (auto p : {w.at, w.local}) o += " " + std::to_string(p.x) + "/" + std::to_string(p.y) + "/" + std::to_string(p.z); ops.push_back(o);
                o = "redessiner"; for (auto& p : q.toRedraw) o += " " + std::to_string(p.x) + "/" + std::to_string(p.y) + "/" + std::to_string(p.z); ops.push_back(o); ops.push_back("changes " + std::to_string(q.changed.size())); ops.push_back("place " + g(q.HudModule::x) + " " + g(q.HudModule::y)); q.loaded = {};
            }
            if (r[1] == "HiveUtils" && r[4].find("dejavus=") != std::string::npos) { std::string o = "vus"; for (auto& q : mod<HiveUtils>(mm, "HiveUtils").pendingMaps) o += " " + q; ops.push_back(o); }
            if (hoverTest && r[1] == "ShulkerPreview") {
                auto& q = mod<ShulkerPreview>(mm, "ShulkerPreview"); std::string o = "apercu " + q.title + " " + std::to_string(q.shown);
                for (float c : {q.tint.r, q.tint.g, q.tint.b, q.tint.a, q.slotTint.r, q.slotTint.g, q.slotTint.b, q.slotTint.a}) o += " " + g(c);
                for (size_t i = 0; i < q.items.size(); ++i) if (q.items[i]) o += " " + std::to_string(i) + ":" + q.items[i]->name;
                ops.push_back(o); q.title.clear(); q.items.clear(); q.tint = q.slotTint = {1, 1, 1, 1};
            }
            if (watched) ops.push_back("restant " + std::to_string(watched->captions.size()));
            if (gains && b.stackChanges) { std::string o = "gains"; for (auto& q : gains->entries) o += " " + q.name + "/" + std::to_string(q.count) + "/" + std::to_string(q.time); ops.push_back(o); }
            if (blocks) { std::string o = "blocs " + std::to_string(blocks->loaded.ready); for (auto& q : blocks->changed) o += " " + std::to_string(q.x) + "/" + std::to_string(q.y) + "/" + std::to_string(q.z); ops.push_back(o); }
            if (lights && r[2] == "8") { std::string o = "cases"; for (auto& q : lights->spots) o += " " + std::to_string(q.at.x) + "/" + std::to_string(q.at.y) + "/" + std::to_string(q.at.z) + "/" + std::to_string(q.light.sky) + "/" + std::to_string(q.light.block); ops.push_back(o); }
            if (hasSize) ops.push_back(g(sz.x) + " " + g(sz.y));
            for (auto& o : split(r[6], '|')) if (!o.empty() && o[0] != '*') { auto p = split(o, ':'); char* at = raw(m) + std::stoi(p[0]); ops.push_back(p[1] == "f" ? g(*reinterpret_cast<float*>(at)) : p[1] == "i" ? std::to_string(*reinterpret_cast<int*>(at)) : p[1] == "q" ? std::to_string(*reinterpret_cast<std::int64_t*>(at)) : std::to_string(int(*reinterpret_cast<unsigned char*>(at)))); }
            if (hasControl) ops.push_back("controle " + g(control.position.x) + " " + g(control.position.y) + " " + g(control.size.x) + " " + g(control.size.y));
            if (I(2) == 8 && r[4].find("mf=") != std::string::npos) ops.push_back("mf " + std::to_string(b.moveFlags));
            if (r[4].find("fov=") != std::string::npos) { auto& o = b.floatOptions[0x2F]; ops.push_back("fov " + g(o.min) + " " + g(o.max) + " " + g(o.value)); }
            auto words = [](const std::string& s) { Row o; for (auto& l : split(s, '\x01')) { for (auto& w : split(l, ' ')) o.push_back(w); o.push_back("|"); } return o; };
            std::string joined; for (size_t i = 0; i < ops.size(); ++i) joined += (i ? "\x01" : "") + esc(ops[i]); std::string ref; for (size_t i = 0; i < r[7].size(); ++i) if (r[7].compare(i, 2, "¤") == 0) { ref += '\x01'; ++i; } else ref += r[7][i];
            got = words(joined); want = words(ref);
            for (int o : {0xC8}) for (auto& q : split(r[6], '|')) if (q == "*" + std::to_string(o)) *reinterpret_cast<void**>(raw(m) + o) = nullptr;
            if (hasControl) *reinterpret_cast<void**>(raw(m) + 0xC8) = nullptr;
            m->enabled = false; m->resetSettings(); if (h) { h->HudModule::x = place.x; h->HudModule::y = place.y; h->centeredHorizontally = place.a; h->centeredVertically = place.b; h->anchor.selected = place.anchor; } b = kept; memory::backend() = {};
        } else if (k == "WAYPOINTS") {
            // waypoints -> JSON -> waypoints
            auto& w = mod<Waypoints>(mm, "Waypoints"); w.resetSettings(); w.enabled = w.favorite = false; w.key = 0; w.visible = true; w.waypoints.clear(); expect(2);
            const auto dump = [&] { std::string o; for (auto& [n, q] : w.waypoints) o += (o.empty() ? "" : ",") + n + "/" + g(q.position.x) + "/" + g(q.position.y) + "/" + g(q.position.z) + "/" + std::to_string(q.dimension) + "/" + g(q.color.r) + "/" + g(q.color.g) + "/" + g(q.color.b) + "/" + g(q.color.a) + "/" + q.world; return o; };
            for (auto& q : split(r[1], ',')) { auto f = split(q, '/'); if (f.size() < 10) continue; auto N = [&](size_t i) { return float(std::atof(f[i].c_str())); }; w.waypoints[f[0]] = {{N(1), N(2), N(3)}, std::stoi(f[4]), {N(5), N(6), N(7), N(8)}, f[9]}; }
            Json j; w.saveConfig(j); w.waypoints["intrus"] = {}; w.loadConfig(j); got = {esc(canon(j)), dump()}; w.waypoints.clear();
        } else if (k == "COMMAND") {
            Command* c = cm.find(r[1]); expect(1); std::string al;
            if (c) { for (auto& a : c->aliases) al += (al.empty() ? "" : "|") + esc(a); got = {esc(c->name), esc(c->description), esc(c->usage), al}; }
        } else if (k == "MENU") {
            if (std::getenv("MENU_TRACE")) { std::printf("> %s\n", r[1].c_str()); std::fflush(stdout); }
            const Row names = split(r[2], ','); const Row now = playMenu(mm, r[3], names, &player); got = {compareMenu(now, split(r[4], '\x1f'), r[1])}; want = {"pareil"};
            if (got[0] != "pareil") { std::printf("MENU %s\n", got[0].c_str()); if (const char* to = std::getenv("MENU_SORTIE")) { std::ofstream f(to, std::ios::app); f << "=== " << r[1] << "\n"; for (auto& x : now) f << x << "\n"; } auto& sc = score[k]; ++sc.second; continue; }
        } else if (k == "TEXT") {
            auto* t = static_cast<TextHudModule*>(mm.find(r[1])); t->modTextType.selected = I(2); t->brackets = I(3);
            if (r[1] == "FPS") b.fps = I(4); else if (r[1] == "PotionCount") static_cast<PotionCount*>(t)->count = I(4);
            else if (r[1] == "ArrowsCount") static_cast<ArrowsCount*>(t)->count = I(4); else if (r[1] == "TotemCount") static_cast<TotemCount*>(t)->count = I(4);
            else if (r[1] == "ComboCounter") static_cast<ComboCounter*>(t)->combo = I(4); else static_cast<ReachDisplay*>(t)->reach = F(4);
            expect(5); got = {esc(t->getText())};
        } else if (k == "CPS") {
            auto& t = mod<CPS>(mm, "CPS"); t.modTextType.selected = I(1); t.brackets = I(2); t.rightCPS = I(3); t.separator.selected = I(4); expect(5); got = {esc(t.getText())};
        } else if (k == "STOPWATCH") {
            auto& t = mod<Stopwatch>(mm, "Stopwatch"); t.running = false; t.elapsed = std::atoll(r[1].c_str()); t.showMilliseconds = I(2); expect(3); got = {esc(t.getText())};
        } else if (k == "ZOOM") {
            auto& z = mod<Zoom>(mm, "Zoom"); z.playSoundOnToggle = false; z.playSoundOnScroll = false; z.scroll = true; z.hideHand = false; z.previousTarget = 0; z.key = 67;
            z.hold = I(2); z.strength = F(3); z.animation = I(4); z.animationOnDisable = I(5); z.animationSpeed = F(6); z.scrollSensitivity = F(7);
            z.scrollOffset = F(8); z.target = F(9); z.current = F(10); z.disabling = I(11); z.enabled = I(12); b.deltaTime = F(13);
            bool cancel = false; const std::string& op = r[1];
            if (op == "scroll0" || op == "scroll1") z.onScroll(op == "scroll1", &cancel); else if (op == "enable") z.onEnable(); else if (op == "disable") z.onDisable();
            else if (op == "frame") z.onFrame(); else z.onKey(67, op == "key1");
            expect(14); got = {g(z.scrollOffset), g(z.target), g(z.previousTarget), g(z.current), z.disabling ? "1" : "0", z.enabled ? "1" : "0"};
        } else if (k == "KEY") {
            Module* m = mm.find(r[1]); m->key = I(3); m->enabled = I(5); const bool down = I(6);
            if (I(2) == 9) m->onKey(I(4), down); else if (I(2) == 30) m->onMouseButton(I(4), down); else m->onControllerButton(I(4), down);
            expect(7); got = {m->enabled ? "1" : "0"};
        } else if (k == "INITPOS") {
            auto* h = static_cast<HudModule*>(mm.find(r[1])); b.gui = {640, 360, 2, 0.5f}; h->x = h->y = -1; h->centeredHorizontally = h->centeredVertically = false; h->anchor.selected = 0;
            h->initPosition(); expect(2); got = {g(h->x), g(h->y), h->centeredHorizontally ? "1" : "0", h->centeredVertically ? "1" : "0", std::to_string(h->anchor.selected)};
        } else if (k == "HUDPOS") {
            auto& h = mod<Minimap>(mm, "Minimap"); b.gui = {F(1), F(2), F(3), 1.0f / F(3)}; h.anchor.selected = I(4); h.centeredHorizontally = I(5); h.centeredVertically = I(6); h.x = F(7); h.y = F(8); h.size = F(9);
            const Vec2 p = h.getPosition(h.x, h.y); const bool hov = h.isHovered(F(10), F(11)); expect(12); got = {g(p.x), g(p.y), hov ? "1" : "0"};
        } else if (k == "RESET") {
            Module* m = mm.find(r[1]); expect(2); b.gui = {640, 360, 2, 0.5f};
            for (Setting* s : m->settings) switch (s->type) {
                case SettingType::Bool: *static_cast<bool*>(s->value) = !std::get<bool>(s->defaultValue); break;
                case SettingType::Float: *static_cast<float*>(s->value) = 123.5f; break;
                case SettingType::Color: *static_cast<Color*>(s->value) = {.1f, .2f, .3f, .4f}; break;
                case SettingType::Enum: { s->options->selected = std::max(0, int(s->options->entries.size()) - 1); break; }
                case SettingType::String: *static_cast<std::string*>(s->value) = "abc"; break;
                case SettingType::Int: case SettingType::Keybind: *static_cast<int*>(s->value) = 77; break;
                default: break;
            }
            m->resetSettings(); std::string o; bool first = true;
            for (Setting* s : m->settings) if (s->value) { o += (first ? "" : "|") + cur(*s); first = false; }
            got = {o};
        } else continue;
        bool ok = got.size() == want.size();
        for (size_t i = 0; ok && i < got.size(); ++i) ok = same(got[i], want[i]);
        auto& sc = score[k]; ++sc.second; if (ok) ++sc.first;
        else if (shown++ < 25) { std::printf("DIFF %s\n   got:", line.c_str()); for (auto& x : got) std::printf(" [%s]", x.c_str()); std::puts(""); }
    }
    int good = 0, all = 0;
    for (auto& [k, s] : score) { std::printf("%-10s %5d / %d\n", k.c_str(), s.first, s.second); good += s.first; all += s.second; }
    int pat = 0; for (auto& s : memory::signatures) pat += memory::Pattern::parse(s.pattern).has_value();
    std::printf("signatures %5d / %d parsed\nTOTAL      %5d / %d\n", pat, int(memory::signatures.size()), good, all);
    return good == all ? 0 : 1;
}
