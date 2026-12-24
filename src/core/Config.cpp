#include "Config.h"
#include <chrono>
#include <filesystem>
#include <format>
#include <fstream>
#include <iterator>
#include "../sdk/Game.h"
#include "GlobalSettings.h"
#include "ModuleManager.h"
namespace fs = std::filesystem;

Config& Config::instance() { static Config c; return c; }

// The DLL has a single folder. Here writing can target another one (Backend::configFolder), so the real client's folder is left alone.
static std::string folder() { const auto& b = sdk::backend(); return b.configFolder.empty() ? b.dataFolder : b.configFolder; }
std::string Config::path(const std::string& n) const { return std::format("{}Configs\\{}.conf", folder(), n); }

static void each(const Config& c, const char* what, const std::function<void(Module&)>& f) {
    for (const auto& m : ModuleManager::instance->modules) {
        if (c.guard) c.guard(*m, what, [&] { f(*m); }); else f(*m);
    }
}

void Config::load(const std::string& wanted, bool create, bool reset) {
    std::error_code e;
    const bool exists = fs::exists(path(wanted), e);
    if (!exists && !create) {
        if (sdk::getLocalPlayer()) sdk::log(std::format("{}Could not load config {}{}{}!", "§c", "§7", wanted, "§c"));
        return;
    }
    name = wanted;
    if (exists) {
        std::ifstream f(path(name), std::ios::binary);
        auto json = Json::parse(std::string(std::istreambuf_iterator<char>(f), {}));
        if (!json) throw std::runtime_error(XS("parse_error"));
        root = std::move(*json);
        root[XS("from")] = XS("OderSo");
        globals().load(root);
        each(*this, "loadConfig", [this](Module& m) { m.loadConfig(root); });
        // eject and menu cannot share a key
        if (ModuleManager::instance->find(XS("ClickGui"))->key == globals().eject) globals().eject = 0x23;
        sdk::backend().commandPrefix = root.contains(XS("prefix")) ? root.at(XS("prefix")).string().at(0) : '.';
    }
    if (reset) {
        root = Json::Object{};
        sdk::backend().commandPrefix = '.';
        globals().load(root);
        each(*this, "loadConfig", [this](Module& m) { m.loadConfig(root); });
    }
    if (create) save(true);
    if (!sdk::getLocalPlayer()) return;
    sdk::log(std::format("{}Successfully {} config {}{}{}!", "§a", exists ? "loaded" : "created", "§7", name, "§a"));
    if (!reminded && name != XS("default")) {
        reminded = true;
        sdk::log(std::format("{}Enter \"{}{}config load default{}\" to load your old config!", "§e", "§f", sdk::backend().commandPrefix, "§e"));
    }
}

void Config::save(bool message) {
    if (folder().empty()) return;                           // no folder: nothing to save
    std::error_code e;
    fs::create_directories(folder() + "Configs", e);
    each(*this, "saveConfig", [this](Module& m) { m.saveConfig(root); });
    globals().save(root);
    root[XS("prefix")] = std::string(1, sdk::backend().commandPrefix);
    root[XS("from")] = XS("OderSo");
    { std::ofstream f(path(name), std::ios::trunc); f << root.dump(4) << '\n'; }
    if (message && sdk::getLocalPlayer()) sdk::log(std::format("{}Successfully saved config {}{}{}!", "§a", "§7", name, "§a"));
}

void Config::remove(const std::string& n) {
    std::error_code e;
    const bool found = fs::is_regular_file(path(n), e), done = found && fs::remove(path(n), e);
    if (!sdk::getLocalPlayer()) return;
    if (!found) sdk::log(std::format("{}Could not delete config {}{}{}!", "§c", "§7", n, "§c"));
    else if (!done) sdk::log(std::format("{}Failed to delete config {}{}{}!", "§c", "§7", n, "§c"));
    else sdk::log(std::format("{}Deleted config {}{}{}!", "§c", "§7", n, "§a"));   // this color mix is original
}

void Config::rename(const std::string& n) {
    fs::rename(path(name), path(n));
    name = n;
}

bool Config::migrate() {
    try {
        fs::create_directories(folder() + "Configs");
        for (const auto& f : fs::directory_iterator(sdk::backend().dataFolder))
            if (f.is_regular_file() && f.path().extension() == ".h") fs::copy_file(f.path(), path(f.path().stem().string()), fs::copy_options::overwrite_existing);
        load(XS("default"), true, false);
        return true;
    } catch (const std::exception&) { return false; }
}

std::vector<std::string> Config::list() const {
    fs::create_directories(folder() + "Configs");
    std::vector<std::string> names;
    for (const auto& f : fs::directory_iterator(folder() + "Configs"))
        if (f.is_regular_file() && f.path().extension() == ".conf") names.push_back(f.path().stem().string());
    return names;
}

void Config::backup(bool message) {
    const std::string from = folder() + "Configs", all = folder() + "ConfigBackups";
    std::error_code e;
    fs::create_directories(from, e);
    fs::create_directories(all, e);
    const auto now = std::chrono::system_clock::now();
    const std::time_t t = std::chrono::system_clock::to_time_t(now);
    std::tm local{};
    localtime_s(&local, &t);
    char stamp[64];
    std::strftime(stamp, sizeof stamp, "%Y-%m-%d_%H.%M.%S", &local);
    const auto ms = std::chrono::duration_cast<std::chrono::milliseconds>(now.time_since_epoch()).count() % 1000;
    const std::string to = std::format("{}\\{}.{:03d}", all, stamp, ms);
    fs::copy(from, to, fs::copy_options::recursive, e);
    if (!message || !sdk::getLocalPlayer()) return;
    sdk::log(e ? std::format("{}Failed to create backup: {}", "§c", e.message()) : std::format("{}Created backup: {}", "§a", to));
}
