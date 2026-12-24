#pragma once
// Images: PNG embedded in the DLL, files on disk, animated GIF. The original embeds stb_image (0xb4d20); here, the Windows decoder.
#include <optional>
#include <span>
#include <string>
#include <vector>
#include "../sdk/Game.h"
namespace game::picture {
std::optional<sdk::Image> decode(std::span<const std::uint8_t> file);   // four bytes per pixel, RGBA
bool savePng(const std::string& path, const sdk::Image& image);
std::optional<sdk::Image> embedded(const std::string& name);            // "mario/logo": DLL resource
struct Frame { sdk::Image image; int milliseconds = 0; };
std::vector<Frame> animation(const std::wstring& path);                 // 0x54300, full images, already layered
}
