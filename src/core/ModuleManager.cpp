#include "ModuleManager.h"
#include "../modules/ParticleMultiplier.h"
#include "../modules/ConDisplay.h"
#include "../modules/ModernKeyHandling.h"
#include "../modules/StickSensitivity.h"
#include "../modules/CinematicCamera.h"
#include "../modules/CustomCrosshair.h"
#include "../modules/DynamicLighting.h"
#include "../modules/GuiScaleChanger.h"
#include "../modules/BetterTooltips.h"
#include "../modules/CustomHitSound.h"
#include "../modules/HiveMapAvoider.h"
#include "../modules/NoAnimTextures.h"
#include "../modules/RenderDistance.h"
#include "../modules/ShulkerPreview.h"
#include "../modules/WeatherChanger.h"
#include "../modules/EntityCulling.h"
#include "../modules/FastInventory.h"
#include "../modules/HealthWarning.h"
#include "../modules/MessageLogger.h"
#include "../modules/Notifications.h"
#include "../modules/BlockOutline.h"
#include "../modules/BlockOverlay.h"
#include "../modules/ChunkBorders.h"
#include "../modules/CloudChanger.h"
#include "../modules/ColorGrading.h"
#include "../modules/HiveUtils.h"
#include "../modules/LightOverlay.h"
#include "../modules/NullMovement.h"
#include "../modules/ToggleSprint.h"
#include "../modules/BetterGrass.h"
#include "../modules/ClickGui.h"
#include "../modules/DeathLogger.h"
#include "../modules/ItemPhysics.h"
#include "../modules/PotionCount.h"
#include "../modules/SkinStealer.h"
#include "../modules/TimeChanger.h"
#include "../modules/ToggleSneak.h"
#include "../modules/BulletHell.h"
#include "../modules/CPSLimiter.h"
#include "../modules/DaysPlayed.h"
#include "../modules/DebugUtils.h"
#include "../modules/FOVChanger.h"
#include "../modules/Fullbright.h"
#include "../modules/GlintColor.h"
#include "../modules/HungerInfo.h"
#include "../modules/LocatorBar.h"
#include "../modules/MotionBlur.h"
#include "../modules/Schematica.h"
#include "../modules/Screenshot.h"
#include "../modules/SlimeChunk.h"
#include "../modules/TextHotkey.h"
#include "../modules/TotemCount.h"
#include "../modules/Arraylist.h"
#include "../modules/DCPrevent.h"
#include "../modules/HurtColor.h"
#include "../modules/NightMode.h"
#include "../modules/Subtitles.h"
#include "../modules/Stopwatch.h"
#include "../modules/ViewModel.h"
#include "../modules/Waypoints.h"
#include "../modules/AntiSpam.h"
#include "../modules/AutoJump.h"
#include "../modules/FogColor.h"
#include "../modules/Freelook.h"
#include "../modules/NoFilter.h"
#include "../modules/NoRender.h"
#include "../modules/SnapLook.h"
#include "../modules/TNTTimer.h"
#include "../modules/Hurtcam.h"
#include "../modules/LowFire.h"
#include "../modules/Nametag.h"
#include "../modules/Requeue.h"
#include "../modules/Tablist.h"
#include "../modules/Hitbox.h"
#include "../modules/LowBob.h"
#include "../modules/PickUp.h"
#include "../modules/DebugMenu.h"
#include "../modules/Swing.h"
#include "../modules/Twerk.h"
#include "../modules/Nick.h"
#include "../modules/Zoom.h"
#include "../modules/EffectDisplay.h"
#include "../modules/ServerDisplay.h"
#include "../modules/ComboCounter.h"
#include "../modules/ReachDisplay.h"
#include "../modules/ArrowsCount.h"
#include "../modules/Coordinates.h"
#include "../modules/PackDisplay.h"
#include "../modules/Keystrokes.h"
#include "../modules/Scoreboard.h"
#include "../modules/PaperDoll.h"
#include "../modules/Watermark.h"
#include "../modules/ArmorHUD.h"
#include "../modules/Biome.h"
#include "../modules/Level.h"
#include "../modules/Position.h"
#include "../modules/BossBar.h"
#include "../modules/Compass.h"
#include "../modules/DayTime.h"
#include "../modules/Minimap.h"
#include "../modules/Clock.h"
#include "../modules/Waila.h"
#include "../modules/Chat.h"
#include "../modules/Ping.h"
#include "../modules/BPS.h"
#include "../modules/CPS.h"
#include "../modules/FPS.h"

ModuleManager::ModuleManager() {
    instance = this;
    modules.push_back(std::make_unique<ParticleMultiplier>());
    modules.push_back(std::make_unique<ConDisplay>());
    modules.push_back(std::make_unique<ModernKeyHandling>());
    modules.push_back(std::make_unique<StickSensitivity>());
    modules.push_back(std::make_unique<CinematicCamera>());
    modules.push_back(std::make_unique<CustomCrosshair>());
    modules.push_back(std::make_unique<DynamicLighting>());
    modules.push_back(std::make_unique<GuiScaleChanger>());
    modules.push_back(std::make_unique<BetterTooltips>());
    modules.push_back(std::make_unique<CustomHitSound>());
    modules.push_back(std::make_unique<HiveMapAvoider>());
    modules.push_back(std::make_unique<NoAnimTextures>());
    modules.push_back(std::make_unique<RenderDistance>());
    modules.push_back(std::make_unique<ShulkerPreview>());
    modules.push_back(std::make_unique<WeatherChanger>());
    modules.push_back(std::make_unique<EntityCulling>());
    modules.push_back(std::make_unique<FastInventory>());
    modules.push_back(std::make_unique<HealthWarning>());
    modules.push_back(std::make_unique<MessageLogger>());
    modules.push_back(std::make_unique<Notifications>());
    modules.push_back(std::make_unique<BlockOutline>());
    modules.push_back(std::make_unique<BlockOverlay>());
    modules.push_back(std::make_unique<ChunkBorders>());
    modules.push_back(std::make_unique<CloudChanger>());
    modules.push_back(std::make_unique<ColorGrading>());
    modules.push_back(std::make_unique<HiveUtils>());
    modules.push_back(std::make_unique<LightOverlay>());
    modules.push_back(std::make_unique<NullMovement>());
    modules.push_back(std::make_unique<ToggleSprint>());
    modules.push_back(std::make_unique<BetterGrass>());
    modules.push_back(std::make_unique<ClickGui>());
    modules.push_back(std::make_unique<DeathLogger>());
    modules.push_back(std::make_unique<ItemPhysics>());
    modules.push_back(std::make_unique<PotionCount>());
    modules.push_back(std::make_unique<SkinStealer>());
    modules.push_back(std::make_unique<TimeChanger>());
    modules.push_back(std::make_unique<ToggleSneak>());
    modules.push_back(std::make_unique<BulletHell>());
    modules.push_back(std::make_unique<CPSLimiter>());
    modules.push_back(std::make_unique<DaysPlayed>());
    modules.push_back(std::make_unique<DebugUtils>());
    modules.push_back(std::make_unique<FOVChanger>());
    modules.push_back(std::make_unique<Fullbright>());
    modules.push_back(std::make_unique<GlintColor>());
    modules.push_back(std::make_unique<HungerInfo>());
    modules.push_back(std::make_unique<LocatorBar>());
    modules.push_back(std::make_unique<MotionBlur>());
    modules.push_back(std::make_unique<Schematica>());
    modules.push_back(std::make_unique<Screenshot>());
    modules.push_back(std::make_unique<SlimeChunk>());
    modules.push_back(std::make_unique<TextHotkey>());
    modules.push_back(std::make_unique<TotemCount>());
    modules.push_back(std::make_unique<Arraylist>());
    modules.push_back(std::make_unique<DCPrevent>());
    modules.push_back(std::make_unique<HurtColor>());
    modules.push_back(std::make_unique<NightMode>());
    modules.push_back(std::make_unique<Subtitles>());
    modules.push_back(std::make_unique<Stopwatch>());
    modules.push_back(std::make_unique<ViewModel>());
    modules.push_back(std::make_unique<Waypoints>());
    modules.push_back(std::make_unique<AntiSpam>());
    modules.push_back(std::make_unique<AutoJump>());
    modules.push_back(std::make_unique<FogColor>());
    modules.push_back(std::make_unique<Freelook>());
    modules.push_back(std::make_unique<NoFilter>());
    modules.push_back(std::make_unique<NoRender>());
    modules.push_back(std::make_unique<SnapLook>());
    modules.push_back(std::make_unique<TNTTimer>());
    modules.push_back(std::make_unique<Hurtcam>());
    modules.push_back(std::make_unique<LowFire>());
    modules.push_back(std::make_unique<Nametag>());
    modules.push_back(std::make_unique<Requeue>());
    modules.push_back(std::make_unique<Tablist>());
    modules.push_back(std::make_unique<Hitbox>());
    modules.push_back(std::make_unique<LowBob>());
    modules.push_back(std::make_unique<PickUp>());
    modules.push_back(std::make_unique<DebugMenu>());
    modules.push_back(std::make_unique<Swing>());
    modules.push_back(std::make_unique<Twerk>());
    modules.push_back(std::make_unique<Nick>());
    modules.push_back(std::make_unique<Zoom>());
    modules.push_back(std::make_unique<EffectDisplay>());
    modules.push_back(std::make_unique<ServerDisplay>());
    modules.push_back(std::make_unique<ComboCounter>());
    modules.push_back(std::make_unique<ReachDisplay>());
    modules.push_back(std::make_unique<ArrowsCount>());
    modules.push_back(std::make_unique<Coordinates>());
    modules.push_back(std::make_unique<PackDisplay>());
    modules.push_back(std::make_unique<Keystrokes>());
    modules.push_back(std::make_unique<Scoreboard>());
    modules.push_back(std::make_unique<PaperDoll>());
    modules.push_back(std::make_unique<Watermark>());
    modules.push_back(std::make_unique<ArmorHUD>());
    modules.push_back(std::make_unique<Biome>());
    modules.push_back(std::make_unique<Level>());
    modules.push_back(std::make_unique<Position>());
    modules.push_back(std::make_unique<BossBar>());
    modules.push_back(std::make_unique<Compass>());
    modules.push_back(std::make_unique<DayTime>());
    modules.push_back(std::make_unique<Minimap>());
    modules.push_back(std::make_unique<Clock>());
    modules.push_back(std::make_unique<Waila>());
    modules.push_back(std::make_unique<Chat>());
    modules.push_back(std::make_unique<Ping>());
    modules.push_back(std::make_unique<BPS>());
    modules.push_back(std::make_unique<CPS>());
    modules.push_back(std::make_unique<FPS>());
}
Module* ModuleManager::find(const std::string& name) const {
    for (const auto& m : modules) if (m->getName() == name) return m.get();
    return nullptr;
}
