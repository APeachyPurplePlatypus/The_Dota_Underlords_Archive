#include "source2/server_game_clients.h"
#include "source2/server_entity_index_lookup.h"

// src: server.dll:0x8506f0 (195 B, vtable 0xf2b998 slot 17). Stores the slot as the command client index,
// then resolves the entity index one above it and reports whether it is a player.
bool CSource2GameClients::SetCommandClient(CPlayerSlot nSlot) {
    g_nCommandClientIndex = nSlot.Get();
    return PlayerByEntityIndex(CEntityIndex(nSlot.Get() + 1)) != nullptr;
}
