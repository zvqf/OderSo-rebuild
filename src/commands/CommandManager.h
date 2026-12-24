#pragma once
#include <memory>
#include "../core/Command.h"
class CommandManager {
public:
    CommandManager();                              // 0x57a8b0; iteration order of the original std::map (key = hash of the name)
    static inline CommandManager* instance = nullptr;  // 0x9784b0
    Command* find(const std::string& nameOrAlias) const;
    std::vector<std::unique_ptr<Command>> commands;
};
