// src: str "sv_clearhinthistory" / "Clear memory of server side hints displayed to the player." (command registration);
//      public Source SDK game/server/hintsystem.cpp
#include "include/hintsystem.h"
#include "source2/client_command_args.h"
#include "source2/server_entity_index_lookup.h"

// server.dll:0x867b20
void CC_ClearHintHistory(const CCommandContext& context, const CCommand& args) {
    CBasePlayer* pPlayer = UTIL_GetCommandClient();
    if (pPlayer && pPlayer->Hints())
        pPlayer->Hints()->ResetHints();
}
