#pragma once
#include "Types.h"
#include "XorStr.h"
class Command {                                    // ctor 0x57e890
public:
    std::string name;                              // 0x08
    std::string description;                       // 0x28
    std::string usage;                             // 0x48
    std::vector<std::string> aliases;              // 0x68
    Command(std::string n, std::string d, std::string u) : name(std::move(n)), description(std::move(d)), usage(std::move(u)) {}
    virtual ~Command() = default;
    virtual bool execute(const std::vector<std::string>& args) = 0;                       // entry 5 of the original vtable
    virtual std::vector<std::string> complete(const std::vector<std::string>&) { return {}; }  // entry 6
};
