// src: public Source SDK game/client/cdll_util.cpp (UTIL_PlayerByUserId)
#include "../../include/source2/client_entity_index_lookup.h"

// client.dll:0x820230 (212 B)
C_BasePlayer* UTIL_PlayerByUserId(int userID) {
    for (int i = 1; i <= g_pClientGlobalVars->m_nMaxClients; i++) {
        C_BasePlayer* pPlayer = UTIL_PlayerByIndex(i);
        if (!pPlayer)
            continue;
        if (pPlayer->GetUserID() == userID)
            return pPlayer;
    }
    return nullptr;
}
