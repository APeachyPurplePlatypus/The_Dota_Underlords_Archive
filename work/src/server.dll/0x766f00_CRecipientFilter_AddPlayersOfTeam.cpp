// src: public Source SDK game/server/recipientfilter.cpp (the player loop over AddRecipient)
#include "source2/server_entity_index_lookup.h"
#include "source2/server_world.h"

// server.dll:0x766f00
void CRecipientFilter::AddPlayersOfTeam(int nTeam) {
    for (int i = 1; i <= gpGlobals->m_nMaxClients; ++i) {
        CBasePlayer* pPlayer = UTIL_PlayerByIndex(i);
        if (pPlayer && pPlayer->m_iTeamNum == nTeam)
            AddRecipient(pPlayer);
    }
}
