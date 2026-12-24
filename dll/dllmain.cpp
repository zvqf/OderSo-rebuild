// DLL of the rebuild. Loaded into Minecraft.Windows.exe, it finds the game's addresses and installs its hooks
// (src/game/Live.cpp); loaded anywhere else, it does nothing. The End key removes everything.
// The original exports nothing; the exported functions only help inspect the result.
#include <windows.h>
#include "commands/CommandManager.h"
#include "core/ModuleManager.h"
#include "game/Live.h"

static ModuleManager& modules() { static ModuleManager m; return m; }
static CommandManager& commands() { static CommandManager c; return c; }

extern "C" {
__declspec(dllexport) int oderso_module_count() { return static_cast<int>(modules().modules.size()); }
__declspec(dllexport) int oderso_command_count() { return static_cast<int>(commands().commands.size()); }
__declspec(dllexport) int oderso_setting_count() {
    int n = 0;
    for (const auto& m : modules().modules) n += static_cast<int>(m->settings.size());
    return n;
}
// The text stays valid until the next call on the same thread.
__declspec(dllexport) const char* oderso_module_name(int i) {
    thread_local std::string s;
    if (i < 0 || i >= oderso_module_count()) return nullptr;
    s = modules().modules[i]->getName();
    return s.c_str();
}
}

// The DLL stays loaded after removal: a game thread may still be leaving it.
static DWORD WINAPI mainThread(LPVOID module) { game::run(module); return 0; }   // 0x452720

BOOL APIENTRY DllMain(HMODULE module, DWORD reason, LPVOID) {   // 0x45b420
    if (reason == DLL_PROCESS_ATTACH) {
        DisableThreadLibraryCalls(module);
        if (const HANDLE t = CreateThread(nullptr, 0, mainThread, module, 0, nullptr)) CloseHandle(t);
    }
    return TRUE;
}
