// src: public Source SDK game/server/recipientfilter.cpp
#include "source2/server_recipient_filter.h"

// server.dll:0x766fe0
void CRecipientFilter::RemovePlayersOfTeam(int nTeam) {
    for (int i = 1; i <= gpGlobals->m_nMaxClients; ++i) {
        CBasePlayer* pPlayer = UTIL_PlayerByIndex(i);
        if (pPlayer && pPlayer->m_iTeamNum == nTeam)
            RemoveRecipient(pPlayer);
    }
}

// server.dll:0x767180
void CRecipientFilter::RemovePlayersNotOnTeamOf(const CBaseEntity* pEntity) {
    if (!pEntity)
        return;
    for (int i = 1; i <= gpGlobals->m_nMaxClients; ++i) {
        CBasePlayer* pPlayer = UTIL_PlayerByIndex(i);
        if (pPlayer && pPlayer->m_iTeamNum != pEntity->m_iTeamNum)
            RemoveRecipient(pPlayer);
    }
}
