#include "GlobalSettings.h"
#include <memory>
#include "Module.h"
#include "XorStr.h"

GlobalSettings& globals() { static GlobalSettings g; return g; }

GlobalSettings::GlobalSettings() {
    const auto add = [this](const char* name, const char* desc, SettingType type, void* value, SettingValue def, std::function<bool()> shown = {}) {
        auto* s = new Setting; s->name = name; s->description = desc; s->type = type; s->value = value; s->defaultValue = std::move(def); s->shownWhen = std::move(shown);
        settings.push_back(s); return s;
    };
    const auto choice = [&](const char* name, const char* desc, EnumSetting* value) { Setting* s = add(name, desc, SettingType::Enum, &value->selected, 0); s->options = value; };
    add(XS("Reset settings"), XS("Resets the settings of this module to their respective default values"), SettingType::Button, nullptr, std::function<void()>([this] { for (Setting* s : settings) { s->reset(); s->clamp(); } }))->min = std::string(XS("Reset"));
    add(XS("Eject"), XS("Key used to eject the client"), SettingType::Keybind, &eject, 35);
    add(XS("Secondary eject key"), XS("A secondary eject key that has to be pressed when in chat (unset = unused)"), SettingType::Keybind, &secondaryEject, 18);
    add(XS("Always use secondary key"), XS(""), SettingType::Bool, &alwaysSecondary, false);
    add(XS("Mouse pos fix"), XS("Fixes mouse positioning issues when going into a GUI (doesn't work properly in inventories as the game sucks)"), SettingType::Bool, &mousePosFix, true);
    add(XS("Inject notification"), XS("Displays a notification when the client is injected"), SettingType::Bool, &injectNotification, true);
    add(XS("Blocked mod notifications"), XS("Displays notifications for modules blocked on servers"), SettingType::Bool, &blockedNotifications, true);
    add(XS("Ignore F1"), XS("Ignores whether the UI is hidden with F1 or not"), SettingType::Bool, &ignoreF1, false);
    profilePicture.add("Head", 0).add("XBL", 1).add("Vanilla", 2);
    choice(XS("Shown profile picture"), XS("Choose whether you want your skin's head or your XBOX profile to be shown as your profile picture for yourself (JsonUI only)"), &profilePicture);
    renderer.add("DirectX 12", 0).add("DirectX 11", 1);
    choice(XS("Renderer"), XS("Which renderer API to use"), &renderer);
    add(XS("VSync disabler"), XS("Disables VSync (BREAKS RAYTRACING RELATED FEATURES UNTIL GAME RESTART)"), SettingType::Bool, &noVSync, false);
    add(XS("Mouse wheel disabler"), XS("Disables scrolling through the hotbar using the mouse wheel"), SettingType::Bool, &noMouseWheel, false);
    add(XS("Old menu animation"), XS("The background cubemap and splash text in the menus will ignore the screen animations setting"), SettingType::Bool, &oldMenuAnimation, false);
    mouseBehavior.add("Last pos", 0).add("Centered", 1).add("Center on move", 2);
    choice(XS("Mouse behavior"), XS("How the mouse should behave when grabbed (=> camera ingame being movable)"), &mouseBehavior);
    add(XS("Auto save"), XS("Automatically saves the config when closing the ClickGUI"), SettingType::Bool, &autoSave, true);
    add(XS("Skybox fix"), XS("Fixes the ingame skybox being rendered incorrectly"), SettingType::Bool, &skyboxFix, false);
    add(XS("Mute chat"), XS("Toggles the mute chat option when pressing the key"), SettingType::Keybind, &muteChat, 0);
    add(XS("No default recipe"), XS("If the inventory is opened with the recipe shown, it'll change to the inventory only tab (survival/adventure only)"), SettingType::Bool, &noDefaultRecipe, false);
    add(XS("Disable chat history keys"), XS("Disables the arrow keys used for scrolling through the chat history"), SettingType::Bool, &noChatHistoryKeys, false);
    add(XS("Highlight copy text"), XS("Highlights the selected text for copying (e.g. in chat)"), SettingType::Bool, &highlightCopy, true);
    add(XS("Highlight copy text color"), XS(""), SettingType::Color, &highlightCopyColor, Color{0, 120 / 255.0f, 215 / 255.0f, 1}, [this] { return highlightCopy; });
    chatBehavior.add("Vanilla", 0).add("Stay", 1).add("Close", 2);
    choice(XS("Chat behavior"), XS("Chat behavior after sending a message or command"), &chatBehavior);
    add(XS("No UI close on DMG"), XS("Prevents UIs (e.g. chat, inventory) from being closed when damaged by e.g. a monster"), SettingType::Bool, &keepOpenOnDamage, false);
    add(XS("No climbing camera offset"), XS("Removes the camera offset when climbing e.g. a ladder with a certain camera angle"), SettingType::Bool, &noClimbingOffset, false);
    add(XS("Quick drop"), XS("Drops the whole hovered stack when the key is pressed"), SettingType::Keybind, &quickDrop, 0);
    add(XS("No inventory item animations"), XS("Disables the animations when shift-clicking on an item or when using inventory hotkeys"), SettingType::Bool, &noItemAnimations, false);
    add(XS("Shift bypass"), XS("Bypass no inventory item animations by pressing shift"), SettingType::Bool, &shiftBypass, true, [this] { return noItemAnimations; });
    add(XS("No inventory close on mouse button 5"), XS("Prevents inventory/containers from closing when the mouse button 5 (usually used to go back a page in browsers for example)"), SettingType::Bool, &keepInventoryOnMouse5, false);
    add(XS("Armor drop fix"), XS("Fixes the inventory not reacting to hovering and clicking after dropping an armor piece with the drop key"), SettingType::Bool, &armorDropFix, true);
    add(XS("No offhand auto place"), XS("Prevents shift-clicked items (e.g. arrows) from being put into the offhand slot"), SettingType::Bool, &noOffhandAutoPlace, false);
    add(XS("No unfocus pause"), XS("Prevents the pause screen from being opened when tabbing out of the game"), SettingType::Bool, &noUnfocusPause, false);
    add(XS("Create config backups"), XS("Creates a backup of the config folder (this setting only has an effect in the default config)"), SettingType::Bool, &configBackups, true);
    add(XS("Make backup"), XS("Makes a backup of the config folder"), SettingType::Button, nullptr, std::function<void()>([this] { if (makeBackup) makeBackup(); }))->min = std::string(XS("Create"));
}

// Old configurations stored these settings with the menu's.
void GlobalSettings::load(const Json& json) {
    for (const char* section : {"global", "ClickGui"})
        if (json.contains(section)) { if (json.at(section).isObject()) loadSettings(settings, json.at(section)); return; }
    for (Setting* s : settings) { s->reset(); s->clamp(); }
}
void GlobalSettings::save(Json& json) const { json.erase(XS("global")); json[XS("global")] = saveSettings(settings); }
