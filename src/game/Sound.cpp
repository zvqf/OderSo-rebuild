#include <windows.h>
#include <winrt/Windows.Foundation.h>
#include <winrt/Windows.Media.Core.h>
#include <winrt/Windows.Media.Playback.h>
#include "Sound.h"
#pragma comment(lib, "windowsapp.lib")
namespace game::sound {
using namespace winrt::Windows::Media;
static bool started = false;
void play(const std::filesystem::path& file, float volume) {
    try {
        const auto player = Playback::BackgroundMediaPlayer::Current();
        player.Source(Playback::MediaPlaybackItem(Core::MediaSource::CreateFromUri(winrt::Windows::Foundation::Uri(file.wstring()))));
        player.Volume(volume); player.Play(); started = true;
    } catch (const winrt::hresult_error&) {}       // unreadable file or missing service: no sound
}
void pause() { if (started) try { Playback::BackgroundMediaPlayer::Current().Pause(); } catch (const winrt::hresult_error&) {} }
}
