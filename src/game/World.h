#pragma once
// Detailed world reading: items, blocks, chunks, light, map. Called under guard by Live.cpp.
#include <optional>
#include "../sdk/Game.h"
#include "Entity.h"
namespace game::world {
void wire();                                       // connects the sdk::Backend functions that read the world
void forget();                                     // world change: the cached addresses are no longer valid
std::optional<sdk::ItemStack> stack(void* s);      // game stack, all fields
void* slotOf(void* container, int i);              // 0x192930
void* region(void* player);                        // BlockSource, composant 0xa2e26a5a
void readBody(void* player);                       // armor, effects, food held, world limits, look
void readTarget(void* player);                     // what the player aims at (0x16b970)
void readHovered(void* manager);                   // hovered slot (0x51bc10)
}
