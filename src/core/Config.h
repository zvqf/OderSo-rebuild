#pragma once
#include <functional>
#include <string>
#include <vector>
#include "Json.h"
class Module;
// Saved configurations: <folder>\Configs\<name>.conf (object 0x977690).
class Config {
public:
    static Config& instance();
    std::string name = "default";                  // 0x30
    Json root;                                     // 0x20: kept between two saves, with unknown keys
    bool reminded = false;                         // 0x97768c
    // Calls action; lets the game binding isolate a faulty module.
    std::function<void(Module& m, const char* what, const std::function<void()>& action)> guard;

    void load(const std::string& name, bool create, bool reset);   // 0x444360
    void save(bool message);                       // 0x448c60
    void remove(const std::string& name);          // 0x44c850
    void rename(const std::string& name);          // 0x44bc70, throws std::filesystem::filesystem_error
    bool migrate();                                // 0x450350: old ".h" configurations
    void backup(bool message);                     // 0x44e230: dated copy of the folder
    std::vector<std::string> list() const;         // end of 0x584b80
    std::string path(const std::string& name) const;
};
