#pragma once
#include "../core/HudModule.h"

// vtable 0x7a8da0, constructor 0x1e2750
class Screenshot final : public Module {
public:
    bool hideUI{};                                // 0x80
    bool printSaved{};                            // 0x81
    bool printFolder{};                           // 0x82
    bool copyToClipboard{};                       // 0x83

    Screenshot();
    std::string getName() override;  // 1 0x1e4070
    std::string getTranslationKey() override;  // 3 0x1e41e0
};
#if defined(_MSC_VER)
ODERSO_OFFSET(Screenshot, hideUI, 0x80);
ODERSO_OFFSET(Screenshot, printSaved, 0x81);
ODERSO_OFFSET(Screenshot, printFolder, 0x82);
ODERSO_OFFSET(Screenshot, copyToClipboard, 0x83);
#endif
