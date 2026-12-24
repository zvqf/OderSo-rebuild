#pragma once
#include <filesystem>
namespace game {
// Connects the rebuild to the Minecraft the DLL is loaded into. Blocking: run it on its own thread.
// Does nothing if the process is not Minecraft or if a required address is missing.
void run(void* dllModule);
// Second half of run(), once the addresses are known (see tests/faux_jeu.cpp).
void attach(const std::filesystem::path& log, const std::filesystem::path& data);
}
