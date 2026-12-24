#pragma once
#include "../core/HudModule.h"

// vtable 0x7ad900, constructor 0x25f9b0
class MessageLogger final : public Module {
public:

    MessageLogger();
    std::string getName() override;  // 1 0x25fc20
    std::string getTranslationKey() override;  // 3 0x25fd90
};
#if defined(_MSC_VER)
#endif
