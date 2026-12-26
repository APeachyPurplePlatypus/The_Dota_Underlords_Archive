// src: str "ent_cancelpendingentfires" (command registration server.dll:0x66b90); public Source SDK game/server/baseentity.cpp
//      CC_Ent_CancelPendingEntFires
#include "source2/client_command_args.h"
#include "source2/server_entity_index_lookup.h"

extern CGameEntitySystem* g_pGameEntitySystem; // src: server.dll:0x12538a0

// server.dll:0x7dc7c0
void CC_Ent_CancelPendingEntFires(const CCommandContext& context, const CCommand& args) {
    CBasePlayer* pPlayer = UTIL_GetCommandClient();
    if (pPlayer && pPlayer->IsPlayer())
        g_pGameEntitySystem->CancelEvents(pPlayer);
}
