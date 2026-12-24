#include "CustomHitSound.h"
#include <algorithm>
#include <cmath>
#include <format>
#include "../core/Memory.h"
#include "../sdk/Game.h"

CustomHitSound::CustomHitSound() : Module(0, Category::Category3, XS("Plays a custom sound when an entity gets hit")) {
    addFloat(XS("Volume"), XS(""), &volume, 0.75f, 0.0f, 1.0f);
}

// 0x3e8140
std::string CustomHitSound::getName() {
    return XS("CustomHitSound");
}

// 0x3e82b0
std::string CustomHitSound::getTranslationKey() {
    return XS("mod.custom_hit_sound.name");
}

// 0x3e9f20
void CustomHitSound::onEnable() {
    if (sdk::backend().soundExists && sdk::backend().soundExists(sound)) return;
    sdk::log(std::format("{}Your hit audio file named \"{}\" doesn't exist! Place it in {}Audio! Path has been copied to your clipboard. Press Win + R, paste the text and hit enter. You can set a custom path with .sethit <file>", XS("§c"), sound, sdk::backend().dataFolder));
    sdk::setClipboard(sdk::backend().dataFolder + XS("Audio"));
}

// 0x3eb440
void CustomHitSound::onDisable() {
    if (sdk::backend().pauseSoundFile) sdk::backend().pauseSoundFile();   // BackgroundMediaPlayer.Current().Pause()
}

// 0x3eb580
void CustomHitSound::loadConfig(const Json& json) {
    Module::loadConfig(json);
    const std::string name = getDisplayName();
    if (!json.contains(name) || json.at(name).isNull()) return;
    const Json saved = json.at(name);
    if (saved.contains(XS("sound")) && !saved.at(XS("sound")).isNull()) sound = saved.at(XS("sound")).string();
}

// 0x3ebdd0
void CustomHitSound::saveConfig(Json& json) {
    Module::saveConfig(json);
    json[getDisplayName()][XS("sound")] = sound;
}

// 0x3ec680
void CustomHitSound::onAttack(void* target) {
    const Vec3 a = sdk::getPlayerPosition(), b = sdk::actorPosition(target);
    const float dx = a.x - b.x, dy = a.y - b.y, dz = a.z - b.z;
    if (std::sqrt(dz * dz + dx * dx + dy * dy) >= 60.0f) return;
    if (sdk::backend().soundExists && !sdk::backend().soundExists(sound)) return;   // 0x3e8440
    if (sdk::backend().playSoundFile) sdk::backend().playSoundFile(sound, volume);
}
