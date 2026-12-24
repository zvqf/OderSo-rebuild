#pragma once
#include <memory>
#include "Module.h"
class ModuleManager {
public:
    ModuleManager();                               // 0x45afc0, same registration order
    static inline ModuleManager* instance = nullptr;   // 0x977580
    Module* find(const std::string& name) const;
    std::vector<std::unique_ptr<Module>> modules;
};
