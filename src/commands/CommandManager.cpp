#include "CommandManager.h"
#include <algorithm>
#include <cctype>
#include <cmath>
#include <format>
#include <stdexcept>
#include "../core/ModuleManager.h"
#include "../core/Config.h"
#include "../core/GlobalSettings.h"
#include "../modules/BlockOverlay.h"
#include "../modules/CustomCrosshair.h"
#include "../modules/CustomHitSound.h"
#include "../modules/HiveUtils.h"
#include "../modules/LocatorBar.h"
#include "../modules/Nick.h"
#include "../modules/Schematica.h"
#include "../modules/TextHotkey.h"
#include "../modules/Waypoints.h"
#include "../sdk/Game.h"

namespace {
using Args = std::vector<std::string>;
// The DLL calls tolower() byte by byte.
std::string lower(std::string s) { for (char& c : s) c = static_cast<char>(std::tolower(static_cast<unsigned char>(c))); return s; }
// Missing arguments: the DLL throws std::exception, caught by the command manager, which prints the usage.
void need(const Args& a, std::size_t n) { if (a.size() < n) throw std::exception(); }
std::string joined(const Args& a, std::size_t from) {
    std::string s;
    for (std::size_t i = from; i < a.size(); ++i) { if (i > from) s += ' '; s += a[i]; }
    return s;
}
template <class T> T& module(const char* name) { return static_cast<T&>(*ModuleManager::instance->find(name)); }
Module* findModule(const std::string& name) {      // 0x437cf0, case-insensitive
    for (const auto& m : ModuleManager::instance->modules) if (lower(m->getName()) == lower(name)) return m.get();
    return nullptr;
}
// Key written in the chat, shared by "bind" and "texthotkey". Prints the error and returns false when it is refused.
bool parseKey(const std::string& written, int& key, std::string& shown) {
    if (written.empty()) throw std::exception();
    const std::string text = lower(written);
    if (text.size() == 1) {
        key = std::toupper(static_cast<unsigned char>(text[0]));
        shown = sdk::keyName(key);
        if (key < '0' || key > 'Z') { sdk::log(std::format("{}Invalid Key! Outside of ASCII range: {}", "§c", shown)); return false; }
        return true;
    }
    if (text.size() == 2 && text[0] == 'm') {               // mouse buttons: -99..-95
        const int button = std::stoi(text.substr(1));
        key = button - 100;
        shown = std::format("Mouse button {}", button);
        if (button >= 1 && button <= 5) return true;
    } else if ((key = sdk::keyNamed(text)) >= 0) {
        shown = text;
        return true;
    }
    sdk::log(std::format("{}Invalid key!", "§c"));
    return false;
}
// Image chosen by a command: 0x41f2b0 and 0x429020 only differ by their texts.
bool chooseImage(const Args& args, Module& m, std::string& image, const char* folder, const char* missing, const char* chosen, const char* hint) {
    need(args, 2);
    const std::string file = joined(args, 1);
    if (!file.ends_with(".png") && !file.ends_with(".jpg") && !file.ends_with(".jpeg") && !file.ends_with(".tga") && !file.ends_with(".gif")) throw std::exception();
    if (!sdk::fileExists(std::string(folder) + "/" + file)) {
        sdk::log(std::vformat(missing, std::make_format_args(file)));
        sdk::setClipboard(std::string(XS("%localappdata%/OderSoClient/Images/")) + folder);
        return true;
    }
    image = file;
    sdk::log("§a" + std::vformat(chosen, std::make_format_args(file)));
    // the DLL decodes a GIF here; the rebuild does it on the first frame (Backend::gifFrame)
    if (!m.enabled) sdk::log(std::string("§a") + hint);
    return true;
}
// Waypoint coordinate: "~" is the player's own, in the middle of the block.
Vec3 waypointPosition(const Args& a, std::size_t from) {
    const Vec3 p = sdk::getPlayerPosition();
    const float here[] = {std::floor(p.x) + 0.5f, std::floor(p.y), std::floor(p.z) + 0.5f};
    float v[3];
    for (int i = 0; i < 3; ++i) v[i] = a.size() <= from || a[from + i] == "~" ? here[i] : std::stof(a[from + i]);
    return {v[0], v[1], v[2]};
}
// Waypoint color: an integer is out of 255, anything else is used as is. Opaque black by default.
Color waypointColor(const Args& a, std::size_t from) {
    float v[4] = {0, 0, 0, 1};
    if (a.size() > from)
        for (int i = 0; i < 4; ++i) {
            const std::string& t = a[from + i];
            v[i] = std::all_of(t.begin(), t.end(), [](unsigned char c) { return std::isdigit(c); }) ? static_cast<float>(std::stoi(t)) / 255.0f : std::stof(t);
        }
    return {v[0], v[1], v[2], v[3]};
}
const char* platformName(int platform) {                    // table 0x7c8c90
    switch (platform) {
        case -1: return "Unknown"; case 1: return "Android"; case 2: return "iOS"; case 3: return "macOS"; case 4: return "Amazon"; case 5: return "GearVR";
        case 7: return "Windows"; case 8: return "Win32"; case 9: return "Dedicated"; case 11: return "Playstation"; case 12: return "Switch"; case 13: return "Xbox";
        case 14: return "WindowsPhone"; case 15: return "Linux";
        default: return "";
    }
}
}

namespace {
// ctor 0x584200, vtable 0x7c3040
struct ConfigCommand final : Command {
    ConfigCommand() : Command(XS("config"), XS("Config stuff"), XS("<load|new|save|delete|migrate|list|rename> [name]")) { aliases = {XS("config"), XS("cfg"), XS("c")}; }
    bool execute(const std::vector<std::string>& args) override {   // 0x584b80
        need(args, 2);
        Config& config = Config::instance();
        const std::string& action = args[1];                        // case-sensitive here
        if (action == XS("load") || action == XS("l") || action == XS("new") || action == XS("n")) {
            need(args, 3);
            config.save(true);
            config.load(args[2], action[0] == 'n', false);
            return true;
        }
        if (action == XS("save") || action == XS("s")) { config.save(true); return true; }
        if (action == XS("delete") || action == XS("d")) { need(args, 3); config.remove(args[2]); return true; }
        if (action == XS("migrate")) {
            if (args.size() >= 3 && args[2] == XS("info")) {
                sdk::log(std::format("{}Copies old configs (.h) to the Configs directory and renames them to NAME.conf. The default config will be loaded after migrating", "§6"));
                return true;
            }
            if (config.migrate()) sdk::log(std::format("{}Successfully migrated configs!", "§a"));
            else sdk::log(std::format("{}Failed to migrate configs", "§c"));
            return true;
        }
        if (action == XS("list")) {
            std::string names;
            for (const std::string& n : config.list()) names += (names.empty() ? "" : ", ") + n;
            if (names.empty()) sdk::log(std::format("{}No configs found", "§c"));
            else sdk::log(std::format("{}Configs: {}{}", "§6", "§a", names));
            return true;
        }
        if (action == XS("rename")) {
            need(args, 3);
            config.rename(args[2]);
            sdk::log(std::format("{}Renamed {}{} {}to {}{}", "§a", "§6", config.name, "§a", "§6", args[2]));   // the current name is already the new one
            return true;
        }
        return false;
    }
};
// ctor 0x58d2c0, vtable 0x7c30c0
struct DodgeCommand final : Command {
    DodgeCommand() : Command(XS("dodge"), XS("Add/Remove/List dodged players"), XS("<add|list|remove|clear> [player]")) { aliases = {XS("dodge")}; }
    bool execute(const std::vector<std::string>& args) override {   // 0x58d880
        need(args, 2);
        auto& hive = module<HiveUtils>("HiveUtils");
        auto& dodged = hive.dodgedMaps;
        const std::string action = lower(args[1]);
        if (action == XS("list")) {
            if (dodged.empty()) { sdk::log(std::format("{}Nobody is dodged", "§c")); return true; }
            sdk::log(std::format("{}Dodged:", "§6"));
            for (const std::string& d : dodged) sdk::log(std::format("{}{}", "§6", d));
            return true;
        }
        if (action == XS("clear")) {                                // 0x359dc0
            dodged.clear();
            sdk::removeFile(hive.dodgedFile);
            sdk::log(std::format("{}Cleared dodged", "§a"));
            return true;
        }
        if (action != XS("add") && action != XS("remove")) return false;
        need(args, 3);
        const std::string name = lower(joined(args, 2));            // names read from the file keep their case
        if (action == XS("add")) {                                  // 0x359790
            if (std::any_of(dodged.begin(), dodged.end(), [&](const std::string& d) { return d.find(name) != std::string::npos; })) {   // 0x3596d0: even in the middle of a name
                sdk::log(std::format("{}{} is already dodged", "§c", name)); return true; }
            dodged.push_back(name);
            sdk::writeText(hive.dodgedFile, name + "\n", true);
            sdk::log(std::format("{}{} is now dodged", "§a", name));
            return true;
        }
        if (std::erase(dodged, name) == 0) { sdk::log(std::format("{}{} isn't dodged", "§c", name)); return true; }   // 0x359980
        if (!dodged.empty()) {                                      // so the last removed name stays in the file
            std::string text;
            for (const std::string& d : dodged) text += d + "\n";
            sdk::writeText(hive.dodgedFile, text, false);
        }
        sdk::log(std::format("{}{} isn't dodged anymore", "§a", name));
        return true;
    }
};
// ctor 0x593190, vtable 0x7c3140
struct HelpCommand final : Command {
    HelpCommand() : Command(XS("help"), XS("Lists all commands"), XS("")) { aliases = {XS("help"), XS("h")}; }
    bool execute(const std::vector<std::string>& args) override {   // 0x5938b0
        sdk::log(XS("=========="));
        for (const auto& c : CommandManager::instance->commands) sdk::log(std::format("{}{} - {}{}", c->name, "§7", "§o", c->description));
        return true;
    }
};
// ctor 0x5a9050, vtable 0x7c3320
struct SeedCommand final : Command {
    SeedCommand() : Command(XS("seed"), XS("Shows you the seed of the world"), XS("[copy]")) { aliases = {XS("seed")}; }
    bool execute(const std::vector<std::string>& args) override {   // 0x5a95d0
        if (!sdk::getLocalPlayer() || !sdk::backend().hasLevel) return true;
        const std::int64_t seed = sdk::backend().seed;
        sdk::log(std::format("{}Seed: {}{}", "§a", "§7", seed));
        if (args.size() >= 2 && lower(args[1]) == XS("copy") && sdk::setClipboard(std::to_string(seed))) sdk::log(std::format("{}Copied seed to clipboard!", "§a"));
        return true;
    }
};
// ctor 0x428a30, vtable 0x7bcb90
struct SetoverlayCommand final : Command {
    SetoverlayCommand() : Command(XS("setoverlay"), XS("Sets the overlay image file for the BlockOverlay module"), XS("<image>")) { aliases = {XS("setoverlay")}; }
    bool execute(const std::vector<std::string>& args) override {   // 0x429020
        auto& m = module<BlockOverlay>("BlockOverlay");
        return chooseImage(args, m, m.image, "BlockOverlay", "Custom block overlay file not found: {}! Folder has been copied to your clipboard",
                           "Successfully set custom block overlay image file to {}", "Enable the BlockOverlay module to display your overlay on blocks!");
    }
};
// ctor 0x59c000, vtable 0x7c3250
struct PlayerinfoCommand final : Command {
    PlayerinfoCommand() : Command(XS("playerinfo"), XS("Gives you basic information of each player on the server (best for realms)"), XS("")) { aliases = {XS("playerinfo"), XS("playerlist")}; }
    bool execute(const std::vector<std::string>& args) override {   // 0x59c7c0
        for (const auto& p : sdk::backend().playerList)
            sdk::log(std::format("{}Name: {}, {}Platform: {}, {}Is Host: {}, {}Actor Unique ID: {}, {}Skin Id: {}", "§a", p.name, "§d", platformName(p.platform), "§9", p.host ? "Yes" : "No", "§e", p.uniqueId, "§b", p.skinId));
        return true;
    }
};
// ctor 0x583680, vtable 0x7c2fc0
struct ClearchatCommand final : Command {
    ClearchatCommand() : Command(XS("clearchat"), XS("Clears the chat, client-side only"), XS("")) { aliases = {XS("clearchat"), XS("cc")}; }
    bool execute(const std::vector<std::string>& args) override {   // 0x583de0
        if (sdk::backend().clearChat) sdk::backend().clearChat();   // clears the message list, then reloads the chat screen
        return true;
    }
};
// ctor 0x5aa650, vtable 0x7c3360
struct ServerCommand final : Command {
    ServerCommand() : Command(XS("server"), XS("Shows information about the server you're playing on"), XS("")) { aliases = {XS("server"), XS("ip")}; }
    bool execute(const std::vector<std::string>& args) override {   // 0x5aae00
        if (!sdk::getLocalPlayer()) throw std::exception();
        const auto& b = sdk::backend();
        if (b.serverHost.empty() && b.serverAddress.empty()) sdk::log(std::format("{}You're not playing on a server.", "§c"));
        else sdk::log(std::format("You're currently playing on:\nIP: {} \nNumerical IP: {} \nPort: {}", b.serverAddress, b.serverHost, b.serverPort));
        return true;
    }
};
// ctor 0x59e780, vtable 0x7c32e0
struct SchematicaCommand final : Command {
    SchematicaCommand() : Command(XS("schematica"), XS("Command to change schematic data for the Schematica module"), XS("<set|pos|rotation|rot> <file|pos|rotation> [X] [Y] [Z] [rotation]")) { aliases = {XS("schematica"), XS("schem")}; }
    bool execute(const std::vector<std::string>& args) override {   // 0x59f000
        need(args, 2);
        auto& s = module<Schematica>("Schematica");
        const std::string action = lower(args[1]);
        if (action == XS("pos")) {
            BlockPos p;
            if (args.size() == 2) {
                const Vec3 at = sdk::getPlayerPosition();
                p = {static_cast<int>(at.x), static_cast<int>(at.y - 1.62f), static_cast<int>(at.z)};   // truncation, not floor()
            } else {
                need(args, 5);
                p = {std::stoi(args[2]), std::stoi(args[3]), std::stoi(args[4])};
            }
            s.x = p.x; s.y = p.y; s.z = p.z;
            sdk::log(std::format("{}Set schematic pos to X: {}, Y: {}, Z: {}", "§a", p.x, p.y, p.z));
            return true;
        }
        if (action == XS("rot") || action == XS("rotation")) {
            int r = args.size() < 3 ? 0 : std::stoi(args[2]);
            if (r != 0 && r != 90 && r != 180 && r != 270) {
                sdk::log(std::format("{}Rotation not a valid value! Setting to 0. Valid: 0, 90, 180, 270", "§c"));
                r = 0;
            }
            s.rot = r;
            sdk::log(std::format("{}Set schematic rotation to {}", "§a", r));
            return true;
        }
        if (action == XS("set")) {
            if (args.size() != 3 && args.size() != 6 && args.size() != 7) throw std::exception();
            const std::string& file = args[2];
            if (!file.ends_with(".schem") && !file.ends_with(".schematic") && !file.ends_with(".litematic") && !file.ends_with(".mcstructure")) {
                sdk::log(std::format("{}Schematic file must end with .schem, .schematic, .litematic or .mcstructure!", "§c"));
                return true;
            }
            const std::string path = sdk::backend().dataFolder + "Schematics\\" + file;
            if (!sdk::pathExists(path)) { sdk::log(std::format("{}File '{}' doesn't exist!", "§c", file)); return true; }
            BlockPos p; int r = 0;
            if (args.size() == 3) {
                const Vec3 at = sdk::getPlayerPosition();
                p = {static_cast<int>(at.x), static_cast<int>(at.y - 1.62f), static_cast<int>(at.z)};
            } else {
                p = {std::stoi(args[3]), std::stoi(args[4]), std::stoi(args[5])};
                if (args.size() == 7) r = std::stoi(args[6]);
            }
            if (r != 0 && r != 90 && r != 180 && r != 270) {
                sdk::log(std::format("{}Rotation not a valid value! Setting to 0. Valid: 0, 90, 180, 270", "§c"));
                r = 0;
            }
            s.schematicFile = path;
            s.x = p.x; s.y = p.y; s.z = p.z; s.rot = r;
            sdk::log(std::format("{}Set schematic file to '{}' at X: {}, Y: {}, Z: {} with rotation: {}", "§a", file, p.x, p.y, p.z, r));
            return true;
        }
        return false;
    }
};
// ctor 0x423600, vtable 0x7bcb50
struct SethitCommand final : Command {
    SethitCommand() : Command(XS("sethit"), XS("Sets the hit sound audio file path for CustomHitSound"), XS("<audio file>")) { aliases = {XS("sethit")}; }
    bool execute(const std::vector<std::string>& args) override {   // 0x423c00
        need(args, 2);
        auto& m = module<CustomHitSound>("CustomHitSound");
        const std::string file = joined(args, 1);
        if (!file.ends_with(".mp3") && !file.ends_with(".wav") && !file.ends_with(".flac") && !file.ends_with(".alac") && !file.ends_with(".ogg") && !file.ends_with(".aac") && !file.ends_with(".wma")) throw std::exception();
        if (!sdk::backend().soundExists || !sdk::backend().soundExists(file)) {
            sdk::log(std::format("Custom hit sound file not found: {}! Folder has been copied to your clipboard", file));
            sdk::setClipboard(XS("%localappdata%/OderSoClient/Audio"));
            return true;
        }
        m.sound = file;
        sdk::log(std::format("{}Successfully set custom hit sound audio file to {}", "§a", file));
        if (!m.enabled) sdk::log(std::format("{}Enable the CustomHitSound module and hit some damageable entity to play the custom hit sound!", "§a"));
        return true;
    }
};
// ctor 0x42dd60, vtable 0x7bcc10
struct TexthotkeyCommand final : Command {
    TexthotkeyCommand() : Command(XS("texthotkey"), XS("Set, list, remove or clear text hotkeys for TextHotkey"), XS("<set|remove|list|clear> [key] [message]")) { aliases = {XS("texthotkey"), XS("thk")}; }
    bool execute(const std::vector<std::string>& args) override {   // 0x42e5b0
        need(args, 2);
        auto& keys = module<TextHotkey>("TextHotkey").hotkeys;
        const std::string action = lower(args[1]);
        if (action == XS("list")) {
            if (keys.empty()) { sdk::log(std::format("{}You don't have any text hotkeys!", "§c")); return true; }
            sdk::log(std::format("{}Text hotkeys + messages:", "§6"));
            for (const auto& [k, text] : keys) sdk::log(std::format("{}{}: {}", "§6", sdk::keyName(k), text));
            return true;
        }
        if (action == XS("clear")) { keys.clear(); sdk::log(std::format("{}Cleared all text hotkeys", "§c")); return true; }
        int k = 0; std::string shown;
        if (action == XS("set")) {
            need(args, 4);
            if (!parseKey(args[2], k, shown)) return true;
            const std::string text = joined(args, 3);
            keys.insert({k, text});                                 // a key already in use keeps its old text, despite the message
            sdk::log(std::format("{}Set \"{}\" to '{}'", "§a", text, shown));
        } else if (action == XS("remove")) {
            need(args, 3);
            if (!parseKey(args[2], k, shown)) return true;
            keys.erase(k);
            if (k < 0) sdk::log(std::format("{}Removed \"{}\"", "§a", shown));
            else sdk::log(std::format("{}Removed '{}'", "§a", shown));
        }
        return true;
    }
};
// ctor 0x58b920, vtable 0x7c3080
struct CoordsCommand final : Command {
    CoordsCommand() : Command(XS("coords"), XS("Prints your coordinates"), XS("[copy]")) { aliases = {XS("coords"), XS("pos")}; }
    bool execute(const std::vector<std::string>& args) override {   // 0x58c0a0
        if (!sdk::getLocalPlayer()) return true;
        const Vec3 p = sdk::getPlayerPosition();
        if (args.size() == 2 && args[1] == XS("copy")) {        // case matters here
            if (sdk::setClipboard(std::format("{:.2f} {:.2f} {:.2f}", p.x, p.y - 1.62f, p.z))) sdk::log(std::format("{}Copied coordinates to clipboard!", "§a"));
            return true;
        }
        sdk::log(std::format("{}X: {:.2f} Y: {:.2f} Z: {:.2f}", "§a", p.x, p.y - 1.62f, p.z));
        return true;
    }
};
// ctor 0x599920, vtable 0x7c31d0
struct NickCommand final : Command {
    NickCommand() : Command(XS("nick"), XS("Sets the nickname for the Nick module"), XS("<name>")) { aliases = {XS("nick")}; }
    bool execute(const std::vector<std::string>& args) override {   // 0x599ef0
        need(args, 2);
        auto& nick = module<Nick>("Nick");
        std::string name = joined(args, 1);
        sdk::log(std::format("{}Successfully set nickname to {}", "§a", name));
        const std::string reset = "§r", styled = "§r§o";              // std::regex_replace in the DLL
        for (std::size_t at = 0; (at = name.find(reset, at)) != std::string::npos; at += styled.size()) name.replace(at, reset.size(), styled);
        nick.nickname = name;
        if (!nick.enabled) sdk::log(std::format("{}Enable the Nick module to nick yourself!", "§a"));
        return true;
    }
};
// ctor 0x59b040, vtable 0x7c3210
struct PanoramaCommand final : Command {
    PanoramaCommand() : Command(XS("panorama"), XS("Creates a panorama at the current position"), XS("<name> [angle]")) { aliases = {XS("panorama")}; }
    bool execute(const std::vector<std::string>& args) override {   // 0x59b630
        need(args, 2);
        const float yaw = args.size() == 3 ? std::stof(args[2]) : 0.0f;
        if (sdk::pathExists(sdk::backend().dataFolder + "Panorama\\" + args[1])) { sdk::log(std::format("{}Panorama '{}' does already exist!", "§c", args[1])); return true; }
        auto& p = sdk::backend().panorama;                          // the capture itself (0x527160, 0x521910) is not reproduced
        p = {};
        p.name = args[1];
        p.active = true;
        p.yaw = std::clamp(yaw, 0.0f, 360.0f);
        return true;
    }
};
// ctor 0x59d990, vtable 0x7c32a0
struct SayCommand final : Command {
    SayCommand() : Command(XS("say"), XS("Sends a chat message"), XS("<message>")) { aliases = {XS("say")}; }
    bool execute(const std::vector<std::string>& args) override {   // 0x59df00
        need(args, 2);
        if (sdk::backend().chat) sdk::backend().chat(joined(args, 1));   // Text packet (9)
        sdk::log(std::format("{}Sent Message", "§a"));
        return true;
    }
};
// ctor 0x594390, vtable 0x7c3190
struct LocatorbarCommand final : Command {
    LocatorbarCommand() : Command(XS("locatorbar"), XS("Manage the LocatorBar player filter list"), XS("<add|remove|clear|list> [name]")) { aliases = {XS("locatorbar"), XS("lb")}; }
    bool execute(const std::vector<std::string>& args) override {   // 0x594b90
        need(args, 2);
        auto& players = module<LocatorBar>("LocatorBar").players;
        const std::string action = lower(args[1]);
        if (action == XS("clear")) {
            const std::size_t n = players.size();
            players.clear();
            sdk::log(std::format("{}Removed {} players from the LocatorBar list!", "§e", n));
            return true;
        }
        if (action == XS("list")) {
            if (players.empty()) { sdk::log(std::format("{}The LocatorBar list is empty!", "§e")); return true; }
            sdk::log(std::format("{}LocatorBar list ({}):", "§a", players.size()));
            for (const std::string& p : players) sdk::log(std::format("{}- {}", "§a", p));
            return true;
        }
        need(args, 3);
        std::string name = joined(args, 2);
        const auto it = std::find_if(players.begin(), players.end(), [&](const std::string& p) { return lower(p) == lower(name); });
        if (action == XS("add")) {
            if (it != players.end()) { sdk::log(std::format("{}{} is already in the LocatorBar list!", "§c", *it)); return true; }
            for (const std::string& p : sdk::backend().onlinePlayers) if (lower(p) == lower(name)) { name = p; break; }   // uses the server's spelling
            players.push_back(name);
            sdk::log(std::format("{}Added {} to the LocatorBar list!", "§a", name));
            return true;
        }
        if (action == XS("remove")) {
            if (it == players.end()) { sdk::log(std::format("{}{} is not in the LocatorBar list!", "§c", name)); return true; }
            const std::string found = *it;
            players.erase(it);
            sdk::log(std::format("{}Removed {} from the LocatorBar list!", "§a", found));
            return true;
        }
        return false;
    }
};
// ctor 0x41ecc0, vtable 0x7bcb10
struct SetcrosshairCommand final : Command {
    SetcrosshairCommand() : Command(XS("setcrosshair"), XS("Sets the crosshair image file for the CustomCrosshair module"), XS("<image>")) { aliases = {XS("setcrosshair")}; }
    bool execute(const std::vector<std::string>& args) override {   // 0x41f2b0
        auto& m = module<CustomCrosshair>("CustomCrosshair");
        return chooseImage(args, m, m.image, "Crosshair", "Custom crosshair file not found: {}! Folder has been copied to your clipboard",
                           "Successfully set custom crosshair image file to {}", "Enable the CustomCrosshair module to display your crosshair!");
    }
};
// ctor 0x591dc0, vtable 0x7c3100
struct EjectCommand final : Command {
    EjectCommand() : Command(XS("eject"), XS("Removes the client from the game. Using \"silent\" as a parameter will remove the ejected text"), XS("[silent]")) { aliases = {XS("eject"), XS("uninject")}; }
    bool execute(const std::vector<std::string>& args) override {   // 0x592990
        // The main thread removes the hooks, then unloads the DLL.
        sdk::backend().silentEject = args.size() >= 2 && args[1] == XS("silent");   // 0x977fd8
        sdk::backend().ejectRequested = true;                                       // 0x977fd9
        return true;
    }
};
// ctor 0x4359a0, vtable 0x7bcc50
struct UnbindCommand final : Command {
    UnbindCommand() : Command(XS("unbind"), XS("unbind modules"), XS("<module|all>")) { aliases = {XS("unbind")}; }
    bool execute(const std::vector<std::string>& args) override {   // 0x435f30
        need(args, 2);
        if (args[1].empty()) throw std::exception();
        if (args[1] == XS("all")) {
            if (args.size() < 3 || args[2] != XS("force")) {
                sdk::log(std::format("{}Are you sure? This will unbind {}ALL{}{} modules!", "§c", "§l", "§r", "§c"));
                sdk::log(std::format("{}Use {}.unbind all force{} to unbind all modules", "§c", "§f", "§c"));
                return true;
            }
            for (const auto& m : ModuleManager::instance->modules) if (m->getName() != XS("ClickGui")) m->key = 0;
            sdk::log(std::format("{}Unbound all modules!", "§e"));
            return true;
        }
        Module* m = findModule(args[1]);
        if (!m) { sdk::log(std::format("{}Could not find module with name: {}", "§c", args[1])); return true; }
        if (m->getName() == XS("ClickGui")) { sdk::log(std::format("{}You can't unbind the key to open the mod menu!", "§c")); return true; }
        m->key = 0;
        sdk::log(std::format("{}Successfully unbound {}!", "§a", m->getName()));
        return true;
    }
};
// ctor 0x438910, vtable 0x7bcc90
struct WaypointCommand final : Command {
    WaypointCommand() : Command(XS("waypoint"), XS("Manage Waypoints"), XS("<add|remove|clear|update> <name> [X] [Y] [Z] [red] [green] [blue] [opacity]")) { aliases = {XS("waypoint"), XS("wp")}; }
    bool execute(const std::vector<std::string>& args) override {   // 0x439100
        need(args, 2);
        auto& m = module<Waypoints>("Waypoints");
        const std::string& action = args[1];                        // case-sensitive here
        if (action == XS("clear")) {
            const std::size_t n = m.waypoints.size();
            m.waypoints.clear();
            sdk::log(std::format("{}Removed {} waypoints!", "§e", n));
            return true;
        }
        need(args, 3);
        const std::string& name = args[2];
        if (name.size() < 2) { sdk::log(std::format("{}Invalid name! Must be more than 1 character!", "§c")); return true; }
        if (name.size() > 30) { sdk::log(std::format("{}Invalid name! Must be less than 30 characters!", "§c")); return true; }
        if (action == XS("add")) {
            if (args.size() != 3 && args.size() != 6 && args.size() != 10) return false;
            const Vec3 at = waypointPosition(args, 3);
            const Color color = waypointColor(args, 6);
            if (!m.add(name, at, sdk::backend().dimension, color, sdk::getWorldName())) { sdk::log(std::format("{}Waypoint \"{}\" already exists", "§c", name)); return true; }
            sdk::log(std::format("{}Successfully added waypoint \"{}\" at X: {:.2f}, Y: {:.2f}, Z: {:.2f}", "§a", name, at.x, at.y, at.z));
            if (!m.enabled) sdk::log(std::format("{}Enable the Waypoints module to see it ingame!", "§e"));
            return true;
        }
        if (action == XS("remove")) {
            if (m.waypoints.erase(name)) sdk::log(std::format("{}Removed waypoint \"{}\"", "§e", name));
            else sdk::log(std::format("{}Unknown waypoint \"{}\"", "§c", name));
            return true;
        }
        if (action != XS("update")) return false;
        if (args.size() == 3) { sdk::log(std::format("{}.wp update {} <pos|color|world>", "§c", name)); return true; }
        const auto it = m.waypoints.find(name);
        if (it == m.waypoints.end()) { sdk::log(std::format("{}Unknown waypoint \"{}\"", "§c", name)); return true; }
        Waypoints::Waypoint& w = it->second;
        if (args[3] == XS("pos")) {
            if (args.size() != 4 && args.size() != 7) { sdk::log(std::format("{}.wp update {} pos <X> <Y> <Z>", "§c", name)); return true; }
            w.position = waypointPosition(args, 4);
            sdk::log(std::format("{}Updated pos of \"{}\" to X: {:.2f}, Y: {:.2f}, Z: {:.2f}", "§a", name, w.position.x, w.position.y, w.position.z));
            return true;
        }
        if (args[3] == XS("color")) {
            if (args.size() != 4 && args.size() != 8) { sdk::log(std::format("{}.wp update {} color <red> <green> <blue> <alpha>", "§c", name)); return true; }
            w.color = waypointColor(args, 4);
            sdk::log(std::format("{}Updated color of \"{}\" to Red: {:.2f}, Green: {:.2f}, Blue: {:.2f}, Opacity: {:.2f}", "§a", name, w.color.r, w.color.g, w.color.b, w.color.a));
            return true;
        }
        if (args[3] == XS("world")) {
            w.world = sdk::getWorldName();
            sdk::log(std::format("{}Updated world of \"{}\" to your current world", "§a", name));
            return true;
        }
        return false;
    }
};
// ctor 0x42d1b0, vtable 0x7bcbd0
struct SetprefixCommand final : Command {
    SetprefixCommand() : Command(XS("setprefix"), XS("Set the prefix for client commands"), XS("<prefix>")) { aliases = {XS("setprefix"), XS("prefix")}; }
    bool execute(const std::vector<std::string>& args) override {   // 0x42d940
        need(args, 2);
        if (args[1].size() != 1) throw std::exception();
        sdk::backend().commandPrefix = args[1][0];              // 0x9784c0
        sdk::log(std::format("{}Set prefix to {}{}", "§a", "§7", args[1][0]));
        return true;
    }
};
// ctor 0x57e110, vtable 0x7c2f80
struct BindCommand final : Command {
    BindCommand() : Command(XS("bind"), XS("Binds modules to specific keys"), XS("<module|list> [key]")) { aliases = {XS("bind"), XS("b")}; }
    bool execute(const std::vector<std::string>& args) override {   // 0x57eca0
        need(args, 2);
        if (lower(args[1]) == XS("list")) {
            sdk::log(std::format("{}Bound modules:", "§6"));
            for (const auto& m : ModuleManager::instance->modules)
                if (m->key != 0) sdk::log(std::format("{}{}: {}", "§a", m->getName(), sdk::keyName(m->key)));
            return true;
        }
        Module* m = findModule(args[1]);
        if (!m) { sdk::log(std::format("{}Could not find module with name: {}", "§c", args[1])); return true; }
        const bool menu = m->getName() == XS("ClickGui");
        if (args.size() < 3) { sdk::log(std::format("{}{} is currently bound to {}", "§c", m->getName(), sdk::keyName(m->key))); return true; }
        if (args[2].empty()) throw std::exception();
        if (lower(args[2]) == XS("none")) {
            if (menu) { sdk::log(std::format("{}You can't unbind the key to open the mod menu!", "§c")); return true; }
            m->key = 0;
            sdk::log(std::format("{}Successfully unbound {}!", "§a", m->getName()));
            return true;
        }
        int k = 0; std::string shown;
        if (!parseKey(args[2], k, shown)) return true;
        if (menu && k == globals().eject) { sdk::log(std::format("{}You can't bind the key to open the mod menu to the same key as ejecting the client!", "§c")); return true; }
        m->key = k;
        sdk::log(std::format("{}The keybind of {} is now '{}'", "§a", m->getName(), shown));
        return true;
    }
};
}

CommandManager::CommandManager() {
    instance = this;
    commands.push_back(std::make_unique<ConfigCommand>());
    commands.push_back(std::make_unique<DodgeCommand>());
    commands.push_back(std::make_unique<HelpCommand>());
    commands.push_back(std::make_unique<SeedCommand>());
    commands.push_back(std::make_unique<SetoverlayCommand>());
    commands.push_back(std::make_unique<PlayerinfoCommand>());
    commands.push_back(std::make_unique<ClearchatCommand>());
    commands.push_back(std::make_unique<ServerCommand>());
    commands.push_back(std::make_unique<SchematicaCommand>());
    commands.push_back(std::make_unique<SethitCommand>());
    commands.push_back(std::make_unique<TexthotkeyCommand>());
    commands.push_back(std::make_unique<CoordsCommand>());
    commands.push_back(std::make_unique<NickCommand>());
    commands.push_back(std::make_unique<PanoramaCommand>());
    commands.push_back(std::make_unique<SayCommand>());
    commands.push_back(std::make_unique<LocatorbarCommand>());
    commands.push_back(std::make_unique<SetcrosshairCommand>());
    commands.push_back(std::make_unique<EjectCommand>());
    commands.push_back(std::make_unique<UnbindCommand>());
    commands.push_back(std::make_unique<WaypointCommand>());
    commands.push_back(std::make_unique<SetprefixCommand>());
    commands.push_back(std::make_unique<BindCommand>());
}
Command* CommandManager::find(const std::string& n) const {
    for (const auto& c : commands) {
        if (c->name == n) return c.get();
        for (const auto& a : c->aliases) if (a == n) return c.get();
    }
    return nullptr;
}
