#pragma once
// CustomHitSound: Windows media player, like the original (MediaSource.CreateFromUri, BackgroundMediaPlayer.Current).
#include <filesystem>
namespace game::sound {
void play(const std::filesystem::path& file, float volume);
void pause();
}
