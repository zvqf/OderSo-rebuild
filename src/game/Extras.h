#pragma once
#include <cstdint>
#include <functional>
#include <windows.h>
namespace game::extras {
struct Context {
    void *client, *mcGame, *instance;
    void** screenView;                             // global 0x977fe0
    bool (*install)(const char* name, std::uintptr_t target, void* detour, void** original);
    bool (*inCode)(std::uintptr_t at);
    void (*session)(const char* what, const std::function<void()>& f);   // runs f under the lock and the guards of Live.cpp
};
void install(const Context& context);              // the rest of 0x50aee0
void remove();                                     // undoes the code patches made here
void setRenderThread(void* levelContext);          // global 0x978084; the context is only valid while the world is drawn
void fixMousePosition();                           // "Mouse pos fix", once per frame, 0x52e290
void screenChanged();
void everyFrame();
void inventoryFrame(void* manager);                // "Quick drop" and "Armor drop fix", 0x51bc10
void centreCursor(void* mouseDevice);              // second half of 0x523de0
}
