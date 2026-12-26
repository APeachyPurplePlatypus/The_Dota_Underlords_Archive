// src: str "use" (command registration); public Source SDK game/server/client.cpp CC_Player_Use
#include "source2/client_command_args.h"
#include "source2/server_entity_index_lookup.h"

// server.dll:0x7ffd10
void CC_Player_Use(const CCommandContext& context, const CCommand& args) {
    CBasePlayer* pPlayer = UTIL_GetCommandClient();
    if (pPlayer && pPlayer->IsPlayer())
        pPlayer->SelectItem(args[1]);
}
