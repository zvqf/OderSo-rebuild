#pragma once
#include <functional>
#include <vector>
#include "Json.h"
#include "Setting.h"
// Settings of the menu's "Global" tab (0x488990, vector 0x9747f0), "global" section of the configurations.
struct GlobalSettings {
    int eject = 35;                               // 0x972c8c
    int secondaryEject = 18;                      // 0x972e90
    bool alwaysSecondary = false;                 // 0x977dc0
    bool mousePosFix = true;                      // 0x972e94
    bool injectNotification = true;               // 0x972c91
    bool blockedNotifications = true;             // 0x9703a8
    bool ignoreF1 = false;                        // 0x977dc1
    EnumSetting profilePicture;                   // 0x970358
    EnumSetting renderer;                         // 0x9702f8
    bool noVSync = false;                         // 0x977dc2
    bool noMouseWheel = false;                    // 0x977dc3
    bool oldMenuAnimation = false;                // 0x977dc4
    EnumSetting mouseBehavior;                    // 0x970318
    bool autoSave = true;                         // 0x972c88
    bool skyboxFix = false;                       // 0x977dc5
    int muteChat = 0;                             // 0x977dc8
    bool noDefaultRecipe = false;                 // 0x977dcc
    bool noChatHistoryKeys = false;               // 0x977dcd
    bool highlightCopy = true;                    // 0x972e95
    Color highlightCopyColor{0, 120 / 255.0f, 215 / 255.0f, 1}; // 0x974808
    EnumSetting chatBehavior;                     // 0x970338
    bool keepOpenOnDamage = false;                // 0x977dce
    bool noClimbingOffset = false;                // 0x977dcf
    int quickDrop = 0;                            // 0x977dd0
    bool noItemAnimations = false;                // 0x977dd4
    bool shiftBypass = true;                      // 0x972e96
    bool keepInventoryOnMouse5 = false;           // 0x977dd5
    bool armorDropFix = true;                     // 0x972e97
    bool noOffhandAutoPlace = false;              // 0x977dd6
    bool noUnfocusPause = false;                  // 0x977dd7
    bool configBackups = true;                    // 0x972e98
    std::vector<Setting*> settings;
    std::function<void()> makeBackup;             // button "Make backup"

    GlobalSettings();
    GlobalSettings(const GlobalSettings&) = delete;
    void load(const Json& json);                  // 0x447010
    void save(Json& json) const;                  // 0x44ab70
};
GlobalSettings& globals();
